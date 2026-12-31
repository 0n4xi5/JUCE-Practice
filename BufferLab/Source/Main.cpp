/*
 ==============================================================================

 This file contains the basic startup code for a JUCE application.

 ==============================================================================
*/

#include <JuceHeader.h>
#include <array>
#include <iostream>

//==============================================================================

// The buffer is passed by reference, so we have access to the original object.
// The gain is passed by value because we only need its value.
void applyGain(juce::AudioBuffer<float>& buffer, float gain)
{
    // Print the memory address of the original buffer.
    std::cout << "The object memory is the original buffer's "
              << &buffer << '\n';

    // Go through all the channels of the buffer.
    for (int channel=0; channel<buffer.getNumChannels(); channel++)
    {
        // Go through all the samples of the current channel.
        for (int sample=0; sample<buffer.getNumSamples(); sample++)
        {
            // Get the value of the current sample.
            float input = buffer.getSample(channel, sample);

            // Multiply the sample by the gain and write it back
            // to the original buffer.
            buffer.setSample(channel, sample, input * gain);
        }
    }
}

// The buffer is passed by value, so a copy of the original object is created.
// Any changes inside this function will affect only the copy.
void applyGainCopy (juce::AudioBuffer<float> buffer, float gain)
{
    // Print the memory address of the copied buffer.
    std::cout << "Here a copy is created with a different address: "
              << &buffer << '\n';

    // Go through all the channels of the copied buffer.
    for (int channel=0; channel<buffer.getNumChannels(); channel++)
    {
        // Go through all the samples of the current channel.
        for (int sample=0; sample<buffer.getNumSamples(); sample++)
        {
            // Get the value of the current sample from the copy.
            float input = buffer.getSample(channel, sample);

            // Apply the gain and write the new value to the copy.
            buffer.setSample(channel, sample, input * gain);

            // Print the processed sample of the copied buffer.
            std::cout << buffer.getSample(channel, sample) << '\n';
        }
    }

    // The copy will be destroyed when the function call is completed.
    // The original buffer will remain unchanged by this function.
    std::cout << "The gain has been applied to the copy and now will be destroyed\n";
}

int main (int argc, char* argv[])
{
    // Create an audio buffer with 1 channel and 4 samples.
    juce::AudioBuffer<float> buffer(1, 4);

    // Print the memory address of the original buffer.
    std::cout << "The address of the buffer is: "
              << &buffer << '\n';

    // Create an array with the values we want to put inside our buffer.
    std::array<float, 4> input{0.2f, 0.4f, -0.6f, 0.8f};

    // Write the values of the array to the first channel of the buffer.
    // Channel 0 is the first and only channel in our mono buffer.
    for (int i=0; i<buffer.getNumSamples(); i++)
    {
        buffer.setSample(0, i, input[i]);
    }

    // Print the original samples before applying any gain.
    for (int i=0; i<buffer.getNumSamples(); i++)
    {
        std::cout << buffer.getSample(0, i) << '\n';
    }

    // Pass the buffer by reference and reduce its samples by half.
    // This function will change the original buffer.
    applyGain(buffer, 0.5f);

    // Print the samples to see the changes in the original buffer.
    for (int i=0; i<buffer.getNumSamples(); i++)
    {
        std::cout << buffer.getSample(0, i) << '\n';
    }

    // Pass the buffer by value.
    // The gain will be applied to a copy and not to the original buffer.
    applyGainCopy(buffer, 0.5f);

    // Print the original buffer again to make sure that
    // applyGainCopy did not change its samples.
    for (int i=0; i<buffer.getNumSamples(); i++)
    {
        std::cout << buffer.getSample(0, i) << '\n';
    }

    return 0;
}
