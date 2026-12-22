#include "audio/Equaliser.h"

class EqualiserTests final : public juce::UnitTest
{
public:
    EqualiserTests() : juce::UnitTest("Equaliser") {}

    void runTest() override
    {
        const auto sampleRate = 44100.0;

        beginTest("Flat settings change nothing");
        {
            const auto stages = makeEqStages({}, sampleRate);

            for (const auto frequency : { 30.0, 440.0, 5000.0, 18000.0 })
                expectWithinAbsoluteError(getEqGain(stages, frequency, sampleRate), 0.0, 0.01);
        }

        beginTest("A band reaches its gain at its own frequency");
        {
            EqSettings settings;
            settings.bands[1].gain = 6.0f;

            const auto stages = makeEqStages(settings, sampleRate);
            expectWithinAbsoluteError(getEqGain(stages, 400.0, sampleRate), 6.0, 0.1);
            expectWithinAbsoluteError(getEqGain(stages, 15000.0, sampleRate), 0.0, 0.1);
        }

        beginTest("The cuts remove the ends of the spectrum");
        {
            EqSettings settings;
            settings.lowCut = 200.0f;
            settings.highCut = 5000.0f;

            const auto stages = makeEqStages(settings, sampleRate);
            expectWithinAbsoluteError(getEqGain(stages, 200.0, sampleRate), -3.0, 0.2);
            expect(getEqGain(stages, 100.0, sampleRate) < -23.0);
            expect(getEqGain(stages, 10000.0, sampleRate) < -23.0);
            expectWithinAbsoluteError(getEqGain(stages, 1000.0, sampleRate), 0.0, 0.1);
        }

        beginTest("Settings survive saving, and bad text gives the defaults");
        {
            const auto rock = getEqPresets()[3].settings;

            expectEquals(EqSettings::fromString(rock.toString()).toString(), rock.toString());
            expectEquals(EqSettings::fromString("garbage").toString(), EqSettings().toString());
        }

        beginTest("The sound follows the curve");
        {
            EqSettings settings;
            settings.bands[1].gain = 6.0f;

            expectWithinAbsoluteError(measureGain(settings, 400.0), 0.0f, 0.2f);
            expectWithinAbsoluteError(measureGain(settings, 15000.0), -6.0f, 0.2f);

            settings.enabled = false;
            expectWithinAbsoluteError(measureGain(settings, 400.0), 0.0f, 0.2f);
        }
    }

private:
    static float measureGain(const EqSettings& settings, double frequency)
    {
        constexpr int numSamples = 4096;

        juce::ToneGeneratorAudioSource tone;
        tone.setAmplitude(0.5f);
        tone.setFrequency(frequency);

        Equaliser equaliser(tone);
        equaliser.setSettings(settings);
        equaliser.prepareToPlay(numSamples, 44100.0);

        juce::AudioBuffer<float> buffer(2, numSamples);
        const juce::AudioSourceChannelInfo info(buffer);

        equaliser.getNextAudioBlock(info);
        equaliser.getNextAudioBlock(info);

        return juce::Decibels::gainToDecibels(buffer.getMagnitude(0, 0, numSamples) / 0.5f);
    }
};

static EqualiserTests equaliserTests;
