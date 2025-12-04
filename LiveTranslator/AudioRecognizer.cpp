#include "AudioRecognizer.h"

#include <iostream>

FAudioRecognizer::FAudioRecognizer(const std::string& ModelPath, const std::string& TokenPath, int InSampleRate, const std::string& Language, AudioRecognizerCallback InCallback, bool bEnableDebug)
	: SampleRate(InSampleRate)
	, Callback(std::move(InCallback))
	, bStop(false)
{
	Config.model_config.sense_voice.model = ModelPath;
	Config.model_config.sense_voice.use_itn = true;
	Config.model_config.sense_voice.language = Language;
	Config.model_config.tokens = TokenPath;
	Config.model_config.num_threads = 4;
	Config.model_config.debug = bEnableDebug;

	std::cout << "Loading model......" << std::endl;

	Recognizer = std::make_unique<sherpa_onnx::cxx::OfflineRecognizer>(sherpa_onnx::cxx::OfflineRecognizer::Create(Config));
	if (!Recognizer || !Recognizer->Get())
	{
		throw "Please check your recognizer config.";
	}

	std::cout << "Loading model done." << std::endl;
}

FAudioRecognizer::~FAudioRecognizer()
{
}

void FAudioRecognizer::Start()
{
}

void FAudioRecognizer::Stop()
{
	bStop = true;
}

void FAudioRecognizer::PushSample(const std::vector<float>& Samples)
{
	if (Samples.empty())
	{
		return;
	}

	std::lock_guard<std::mutex> Lock(QueueMutex);
	SampleQueue.emplace(Samples);
	QueueCond.notify_one();
}

void FAudioRecognizer::ProcessWork()
{
	while (!bStop)
	{
		std::vector<float> Samples;
		{
			std::unique_lock<std::mutex> Lock(QueueMutex);
			while (SampleQueue.empty() && !bStop)
			{
				QueueCond.wait(Lock);
			}

			if (bStop)
			{
				break;
			}

			Samples = SampleQueue.front();
			SampleQueue.pop();
		}

		sherpa_onnx::cxx::OfflineStream Stream = Recognizer->CreateStream();
		Stream.AcceptWaveform(SampleRate, Samples.data(), Samples.size());

		Recognizer->Decode(&Stream);

		Callback(Recognizer->GetResult(&Stream));
	}
}
