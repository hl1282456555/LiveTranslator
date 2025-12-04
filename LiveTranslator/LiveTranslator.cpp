// cxx-api-examples/sense-voice-simulate-streaming-microphone-cxx-api.cc
// Copyright (c)  2025  Xiaomi Corporation

//
// This file demonstrates how to use sense voice with sherpa-onnx's C++ API
// for streaming speech recognition from a microphone.
//
// clang-format off
//
// wget https://github.com/k2-fsa/sherpa-onnx/releases/download/asr-models/silero_vad.onnx
//
// wget https://github.com/k2-fsa/sherpa-onnx/releases/download/asr-models/sherpa-onnx-sense-voice-zh-en-ja-ko-yue-2024-07-17.tar.bz2
// tar xvf sherpa-onnx-sense-voice-zh-en-ja-ko-yue-2024-07-17.tar.bz2
// rm sherpa-onnx-sense-voice-zh-en-ja-ko-yue-2024-07-17.tar.bz2
//
// clang-format on

#include <windows.h>

#include <iostream>
#include <limits>

#include "llama.h"

#include "Microphone.h"
#include "VadProcessor.h"
#include "AudioRecognizer.h"

std::string getExeDirA()
{
    char path[MAX_PATH] = { 0 };
    GetModuleFileNameA(NULL, path, MAX_PATH);  // 获取完整路径

    std::string fullPath = path;
    size_t pos = fullPath.find_last_of("\\/");

    if (pos != std::string::npos)
        return fullPath.substr(0, pos); // 返回目录部分
    else
        return ""; // 未找到分隔符
}

static int RecordCallback(const void* input_buffer,
    void* /*output_buffer*/,
    unsigned long frames_per_buffer,  // NOLINT
    const PaStreamCallbackTimeInfo* /*time_info*/,
    PaStreamCallbackFlags /*status_flags*/,
    void* /*user_data*/)
{

    return paComplete;
}

int main() 
{
    SetConsoleOutputCP(CP_UTF8);

    ggml_backend_load_all();

    FMicrophone Micphone;

    Micphone.PrintDevices();

    int DeviceCount = Micphone.GetDeviceCount();

    int DeviceIndex = -1;
    while (true)
    {
        std::cout << "Please choose your micphone (Enter to default): ";
        std::cin >> DeviceIndex;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (DeviceIndex < 0 || DeviceIndex >= DeviceCount)
        {
            DeviceIndex = 0;
            std::cout << "Wrong choice, please try again!" << std::endl;
        }
        else
        {
            break;
        }
    }

    int SampleRate = 16000;
    Micphone.OpenDevice(DeviceIndex, SampleRate, 1, RecordCallback, nullptr);

    return 0;
}