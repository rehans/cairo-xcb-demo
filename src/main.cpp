#include <cairo/cairo-xcb.h>
#include <cairo/cairo.h>
#include <iostream>

constexpr auto kWidth  = 1280;
constexpr auto kHeight = 720;

static auto get_visual_type(xcb_screen_t* screen) -> xcb_visualtype_t*
{
    xcb_visualtype_t* visual_type;

    xcb_depth_iterator_t iter_depths =
        xcb_screen_allowed_depths_iterator(screen);
    for (; iter_depths.rem; xcb_depth_next(&iter_depths))
    {
        xcb_depth_t* depth = iter_depths.data;

        xcb_visualtype_iterator_t iter_visuals =
            xcb_depth_visuals_iterator(depth);
        for (; iter_visuals.rem; xcb_visualtype_next(&iter_visuals))
        {
            xcb_visualtype_t* visual_type_current = iter_visuals.data;

            if (visual_type_current->visual_id == screen->root_visual)
            {
                visual_type = visual_type_current;
                return visual_type;
            }
        }
    }

    return nullptr;
}

int main()
{
    auto connection            = xcb_connect(NULL, NULL);
    const xcb_setup_t* setup   = xcb_get_setup(connection);
    xcb_screen_iterator_t iter = xcb_setup_roots_iterator(setup);
    xcb_screen_t* screen       = iter.data;
    auto visual_type           = get_visual_type(screen);

    uint32_t value_mask   = XCB_CW_BACK_PIXEL | XCB_CW_EVENT_MASK;
    uint32_t value_list[] = {
        screen->white_pixel,
        XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_BUTTON_PRESS,
    };

    auto window = xcb_generate_id(connection);

    xcb_create_window(connection,                    /* Connection          */
                      XCB_COPY_FROM_PARENT,          /* depth (same as root)*/
                      window,                        /* window Id           */
                      screen->root,                  /* parent window */
                      0, 0,                          /* x, y                */
                      kWidth, kHeight,               /* width, height       */
                      10,                            /* border_width        */
                      XCB_WINDOW_CLASS_INPUT_OUTPUT, /* class */
                      screen->root_visual,           /* visual              */
                      value_mask, value_list);       /* masks, not used yet */

    xcb_map_window(connection, window);
    xcb_flush(connection);

    auto surface = cairo_xcb_surface_create(connection, window, visual_type,
                                            kWidth, kHeight);
    auto device  = cairo_surface_get_device(surface);

    auto dev_refc = cairo_device_get_reference_count(device); // refcount == 3
    cairo_surface_destroy(surface);
    xcb_disconnect(connection);
    dev_refc = cairo_device_get_reference_count(device); // refcount == 1

    /*
        At this point
        * dev_refc == 1.
        * cairo_device_finish(...) has not been called internally
        * xcb connection not removed from static cairo's connections list
       (https://gitlab.freedesktop.org/cairo/cairo/-/blob/master/src/cairo-xcb-connection.c?ref_type=heads#L89)
    */

    std::cout << "Device refcount: " << dev_refc << std::endl;

    return 0;
}