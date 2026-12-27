#include "xinput_driver.h"

#include <string.h>
#include "device/usbd.h"
#include "common/tusb_verify.h"
#include "device/usbd_pvt.h"
#include "gamepad/xinput_constants.h"


struct Endpoints
{
    uint8_t in;
    uint8_t out;
};

struct Endpoints_buff
{
    TUD_EPBUF_DEF(in, XINPUT_EP_BUFSIZE);
    TUD_EPBUF_DEF(out, XINPUT_EP_BUFSIZE);
};

static struct Endpoints endpoints;
static struct Endpoints_buff endpoints_buff;

static bool xinput_ready(void) {
  uint8_t const rhport = 0;
  return tud_ready() && (endpoints.in != 0) && !usbd_edpt_busy(rhport, endpoints.in);
}

bool send_xinput_report(const uint8_t *report)
{
    if(!xinput_ready())
        return false;
    
    const uint8_t rhport = 0;

    TU_VERIFY(usbd_edpt_claim(rhport, endpoints.in));
    TU_VERIFY(0 == tu_memcpy_s(endpoints_buff.in, XINPUT_EP_BUFSIZE, report, XINPUT_REPORT_SIZE));

    return usbd_edpt_xfer(rhport, endpoints.in, endpoints_buff.in, XINPUT_REPORT_SIZE);
}

static void xinput_init(void)
{
    memset(&endpoints, 0, sizeof(struct Endpoints));
}

static bool xinput_deinit(void) { return true; }

static void xinput_reset(uint8_t rhport)
{
    (void)rhport;
    memset(&endpoints, 0, sizeof(struct Endpoints));
}

static uint16_t xinput_open(uint8_t rhport, tusb_desc_interface_t const *desc_itf, uint16_t max_len)
{
    TU_VERIFY(XINPUT_CLASS == desc_itf->bInterfaceClass, 0);
    TU_VERIFY(XINPUT_SUB_CLASS == desc_itf->bInterfaceSubClass, 0);

    uint16_t const drv_len = sizeof(tusb_desc_interface_t) + desc_itf->bNumEndpoints * sizeof(tusb_desc_endpoint_t) + XINPUT_UNKNOW_DESC_SIZE;
    TU_VERIFY(max_len >= drv_len, 0);

    uint8_t const *p_desc = (uint8_t const *)desc_itf;

    p_desc = tu_desc_next(p_desc);
    TU_ASSERT(XINPUT_DESC_TYPE == tu_desc_type(p_desc), 0);
    p_desc = tu_desc_next(p_desc);

    TU_ASSERT(usbd_open_edpt_pair(rhport, p_desc, desc_itf->bNumEndpoints, TUSB_XFER_INTERRUPT, &endpoints.out, &endpoints.in), 0);

    if (endpoints.out)
    {
        TU_ASSERT(usbd_edpt_xfer(rhport, endpoints.out, endpoints_buff.out, XINPUT_EP_BUFSIZE), drv_len);
    }

    return drv_len;
}

static bool xinput_control_xfer_cb(uint8_t rhport, uint8_t stage, tusb_control_request_t const *request)
{
    (void)rhport;
    (void)stage;
    (void)request;

    return false;
}

static bool xinput_xfer_cb(uint8_t rhport, uint8_t ep_addr, xfer_result_t result, uint32_t xferred_bytes)
{
    (void)result;
    (void)xferred_bytes;

    if (ep_addr == endpoints.out)
    {
        TU_ASSERT(usbd_edpt_xfer(rhport, endpoints.out, endpoints_buff.out, XINPUT_EP_BUFSIZE));
    }

    return true;
}

static usbd_class_driver_t const xinput_driver = {
#if CFG_TUSB_DEBUG >= 2
    .name = "XINPUT",
#endif
    .init = xinput_init,
    .deinit = xinput_deinit,
    .reset = xinput_reset,
    .open = xinput_open,
    .control_xfer_cb = xinput_control_xfer_cb,
    .xfer_cb = xinput_xfer_cb,
    .sof = NULL};

// Implement callback to add our custom driver
usbd_class_driver_t const *usbd_app_driver_get_cb(uint8_t *driver_count)
{
    *driver_count = 1;
    return &xinput_driver;
}