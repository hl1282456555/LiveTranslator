// sherpa-onnx/csrc/microphone.cc
//
// Copyright (c)  2022-2023  Xiaomi Corporation

#include "Microphone.h"

#include <iostream>
#include <iomanip>
#include <windows.h>

FMicrophone::FMicrophone() 
{
    PaError err = Pa_Initialize();
    if (err != paNoError) 
    {
        std::cerr << "portaudio error: " << Pa_GetErrorText(err) << std::endl;
        exit(-1);
    }
}

FMicrophone::~FMicrophone() 
{
    CloseDevice();
    PaError err = Pa_Terminate();
    if (err != paNoError) 
    {
        std::cerr << "portaudio error: " << Pa_GetErrorText(err) << std::endl;
    }
}

int FMicrophone::GetDeviceCount() const 
{ 
    return Pa_GetDeviceCount(); 
}

int FMicrophone::GetDefaultInputDevice() const 
{
    return Pa_GetDefaultInputDevice();
}

void FMicrophone::PrintDevices() const
{
    int DefaultIndex = Pa_GetDefaultInputDevice();
    int num_devices = Pa_GetDeviceCount();
    std::cout << "================ Input devices ================" << std::endl;
    for (int i = 0; i < num_devices; ++i) 
    {
        const PaDeviceInfo* info = Pa_GetDeviceInfo(i);
        std::cout << std::setfill(' ') << (DefaultIndex == i ? "*" : " ") << "[" << std::setw(2) << i << "] - " << info->name << std::endl;
    }

    std::cout << "===============================================" << std::endl;
}

bool FMicrophone::OpenDevice(int index, int sample_rate, int channel, PaStreamCallback cb, void* userdata) 
{
    if (index < 0 || index >= Pa_GetDeviceCount())
    {
        std::cerr << "Invalid device index: " << index << std::endl;
        return false;
    }

    const PaDeviceInfo* info = Pa_GetDeviceInfo(index);
    if (!info)
    {
        std::cerr << "No device info found for index: " << index << std::endl;
        return false;
    }

    CloseDevice();

    std::cout << "Use device: " << index << std::endl;
    std::cout << "  Name: " << info->name << std::endl;
    std::cout << "  Max input channels: " << info->maxInputChannels << std::endl;

    PaStreamParameters param;
    param.device = index;
    param.channelCount = channel;
    param.sampleFormat = paFloat32;
    param.suggestedLatency = info->defaultLowInputLatency;
    param.hostApiSpecificStreamInfo = nullptr;

    PaError err = Pa_OpenStream(&stream, &param, nullptr, /* &outputParameters, */
            sample_rate,
            0,          // frames per buffer
            paClipOff,  // we won't output out of range samples
            // so don't bother clipping them
            cb, userdata);

    if (err != paNoError)
    {
        std::cerr << "portaudio error: " << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    err = Pa_StartStream(stream);
    std::cout << "Start recording micphone audio......" << std::endl;

    if (err != paNoError)
    {
        std::cerr << "portaudio error: " << Pa_GetErrorText(err) << std::endl;
        CloseDevice();
        return false;
    }
    return true;
}

void FMicrophone::CloseDevice() {
    if (stream)
    {
        PaError err = Pa_CloseStream(stream);
        if (err != paNoError)
        {
            std::cerr << "Pa_CloseStream error: " << Pa_GetErrorText(err) << std::endl;
        }
        stream = nullptr;
    }
}
