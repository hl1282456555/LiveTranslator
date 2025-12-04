// sherpa-onnx/csrc/microphone.h
//
// Copyright (c)  2022-2023  Xiaomi Corporation

#ifndef SHERPA_ONNX_CSRC_MICROPHONE_H_
#define SHERPA_ONNX_CSRC_MICROPHONE_H_

#include <string>

#include "portaudio.h"  // NOLINT

class FMicrophone {
public:
    FMicrophone();
    ~FMicrophone();

    int GetDeviceCount() const;
    int GetDefaultInputDevice() const;
    void PrintDevices() const;

    bool OpenDevice(int index, int sample_rate, int channel, PaStreamCallback cb, void* userdata);

    void CloseDevice();

private:
    PaStream* stream = nullptr;
};

#endif  // SHERPA_ONNX_CSRC_MICROPHONE_H_