#ifndef VAD_PROCESSOR_H
#define VAD_PROCESSOR_H

#include <string>
#include <functional>
#include <vector>

#include "sherpa-onnx/c-api/cxx-api.h"

class FVadProcessor
{
public:
	typedef std::function<void(const std::vector<float>&)> VadSliceCallback;

	FVadProcessor(const std::string& ModelPath, VadSliceCallback InCallback, int AudioSampleRate, int VadSampleRate = 16000, bool bEnableDebug = false);
	~FVadProcessor();

	void PushSamples(const std::vector<float>& InSamples);

protected:
	sherpa_onnx::cxx::VadModelConfig Config;
	std::unique_ptr<sherpa_onnx::cxx::VoiceActivityDetector> Detector;
	std::unique_ptr<sherpa_onnx::cxx::LinearResampler> Resampler;

	size_t Offset;
	bool bSpeechStarted;
	std::vector<float> Buffer;

	VadSliceCallback Callback;
};

#endif