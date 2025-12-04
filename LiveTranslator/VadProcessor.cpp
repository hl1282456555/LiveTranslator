#include "VadProcessor.h"

#include <exception>
#include <algorithm>

FVadProcessor::FVadProcessor(const std::string& ModelPath, VadSliceCallback InCallback, int AudioSampleRate, int VadSampleRate, bool bEnableDebug)
	: Offset(0)
	, bSpeechStarted(false)
	, Callback(std::move(InCallback))
{
	using namespace sherpa_onnx::cxx;

	Config.silero_vad.model = ModelPath;
	Config.silero_vad.threshold = 0.3;
	Config.silero_vad.min_silence_duration = 0.3;
	Config.silero_vad.min_speech_duration = 0.25;
	Config.silero_vad.max_speech_duration = 20;
	Config.silero_vad.window_size = 512;
	
	Config.sample_rate = VadSampleRate;
	Config.debug = bEnableDebug;

	Detector = std::make_unique<VoiceActivityDetector>(VoiceActivityDetector::Create(Config, 20));
	if (!Detector->Get())
	{
		throw "Failed to create VAD. Please check your config.";
	}

	if (AudioSampleRate != VadSampleRate)
	{
		float MinFreq = std::min<float>(AudioSampleRate, VadSampleRate);
		float Lowpass_Cutoff = 0.99 * 0.5 * MinFreq;
		Resampler = std::make_unique<LinearResampler>(LinearResampler::Create(AudioSampleRate, VadSampleRate, Lowpass_Cutoff, 6));
		if (!Resampler->Get())
		{
			throw "Failed to create resampler. Please check your config";
		}
	}
}

FVadProcessor::~FVadProcessor()
{
}

void FVadProcessor::PushSamples(const std::vector<float>& InSamples)
{
	if (Resampler && Resampler->Get())
	{
		std::vector<float> Resampled = Resampler->Resample(InSamples.data(), InSamples.size(), false);
		Buffer.insert(Buffer.end(), Resampled.begin(), Resampled.end());
	}
	else
	{
		Buffer.insert(Buffer.cend(), InSamples.cbegin(), InSamples.cend());
	}

	for (; Offset + Config.silero_vad.window_size < Buffer.size(); Offset += Config.silero_vad.window_size)
	{
		Detector->AcceptWaveform(Buffer.data() + Offset, Config.silero_vad.window_size);
		if (!bSpeechStarted && Detector->IsDetected())
		{
			bSpeechStarted = true;
		}
	}

	if (!bSpeechStarted)
	{
		if (Buffer.size() > 10 * Config.silero_vad.window_size)
		{
			Offset -= Buffer.size() - 10 * Config.silero_vad.window_size;
			Buffer = { Buffer.end() - 10 * Config.silero_vad.window_size, Buffer.end() };
		}
	}

	while (!Detector->IsEmpty())
	{
		sherpa_onnx::cxx::SpeechSegment Segment = Detector->Front();
		Detector->Pop();

		Callback(Segment.samples);

		Buffer.clear();
		Offset = 0;

		bSpeechStarted = false;
	}
}
