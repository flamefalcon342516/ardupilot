#pragma once

class AP_AHRS;
class GCS;

class AP_AltMonitor {
public:
    void init(AP_AHRS &ahrs,GCS &gcs);

    void send_alt_gcs();
    void height_check();

private:
    AP_AHRS *_ahrs{nullptr};
    GCS *_gcs{nullptr};
    
};    