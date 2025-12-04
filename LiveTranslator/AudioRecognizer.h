#ifndef AUDIO_RECOGNIZER_H_
#define AUDIO_RECOGNIZER_H_

#include <string>
#include <vector>
#include <queue>
#include <functional>

#include <mutex>
#include <thread>
#include <condition_variable>

#include "sherpa-onnx/c-api/cxx-api.h"

class FAudioRecognizer
{
public:
	typedef std::function<void(sherpa_onnx::cxx::OfflineRecognizerResult)> AudioRecognizerCallback;

	FAudioRecognizer(const std::string& ModelPath, const std::string& TokenPath, int InSampleRate, const std::string& Language, AudioRecognizerCallback InCallback, bool bEnableDebug = false);
	~FAudioRecognizer();

	void Start();
	void Stop();

	void PushSample(const std::vector<float>& Samples);

protected:
	void ProcessWork();

protected:
	sherpa_onnx::cxx::OfflineRecognizerConfig Config;
	std::unique_ptr<sherpa_onnx::cxx::OfflineRecognizer> Recognizer;

	int SampleRate;
	AudioRecognizerCallback Callback;

	bool bStop;
	std::mutex QueueMutex;
	std::condition_variable QueueCond;
	std::queue<std::vector<float>> SampleQueue;
};

#endif