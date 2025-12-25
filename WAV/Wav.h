#pragma once 

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct WavFile {
    unsigned int ChunkID;  // RIFF
    unsigned int FileSize;  // Size of Wav file
    unsigned int Format;    // WAVE
    unsigned int SubChunk1ID; // "fmt "
    unsigned int SubChunk1Size; // size of above data
    unsigned short AudioFormat; // default value 1
    unsigned short NumChannels; // default value 2
    unsigned int SampleRate; // Number of Samples per second, Common values are 44100 (CD), 48000 (DAT).
    unsigned int ByteRate;  // (Sample Rate * BitsPerSample * Channels) / 8.
    unsigned short BlockAlign; // value 4
    unsigned short BitsPerSample; // value 16
    unsigned int SubChunk2ID; // begin data chunk value = "data"
    unsigned int SubChunk2Size; // size of data section
} __attribute__((packed));

class Wav {
    public:
    signed short* readwavdata(const char* filename);
    int wavdatasize(const char* filename);
    void writewav(const char* filename, unsigned int size, signed short *data, int samplepersecond);
    int getsamplepersecond(const char* filename);
    unsigned int getsamplesizeforfft(unsigned int sample);
};

// WavFile readwav(const char* filename);
// int wavdata_size(const char* filename);