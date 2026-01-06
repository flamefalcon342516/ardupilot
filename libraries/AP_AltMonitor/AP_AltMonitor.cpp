#include <AP_AHRS/AP_AHRS.h>
#include <GCS_MAVLink/GCS.h>
#include "AP_AltMonitor.h"

void AP_AltMonitor::init(AP_AHRS &ahrs, GCS &gcs) {
    _ahrs = &ahrs;
    _gcs = &gcs;
}

void AP_AltMonitor::send_alt_gcs(){

    float h = 0.0f;
    _ahrs->get_relative_position_D_home(h);
    float alt = -h;

    char msg[50];
    snprintf(msg, sizeof(msg), "ALT: %.2f m ", alt);
    _gcs->send_text(MAV_SEVERITY_INFO, "%s", msg);
}

void AP_AltMonitor::height_check(){

    if (!_ahrs || !_gcs) {
        return;
    }

    float h = 0.0f;
    _ahrs->get_relative_position_D_home(h);
    float alt = -h;

    if (alt>10.0f) {
        _gcs->send_text(MAV_SEVERITY_INFO, "EXCEEDED 10m");
    }
}