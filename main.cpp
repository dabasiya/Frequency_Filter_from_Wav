#include "WAV/Wav.h"
#include "FFT/FFT.h"
#include <math.h>
#include <limits.h>
#include <stdlib.h>

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <input.wav> <output.wav>" << std::endl;
        return 1;
    }

    Wav wav;


    unsigned int second = 1;
    unsigned int samplespersec = 44100;
    unsigned int frequency2 = 600;
    unsigned int totalsample = second * samplespersec;


    signed short* audiodata = wav.readwavdata(argv[1]);
    if (audiodata == nullptr) {
        std::cerr << "Error: Failed to read input file: " << argv[1] << std::endl;
        return 1;
    }
    unsigned int audiosize = wav.wavdatasize(argv[1]);
    std::cout << "Loaded audio: " << audiosize << " bytes" << std::endl;

    unsigned int samplesizeforfft = wav.getsamplesizeforfft(audiosize / sizeof(signed short));

    std::vector<std::complex<double>> complexdata(samplesizeforfft);

    unsigned int numsamples = audiosize / sizeof(signed short);
    
    
    for (size_t i = 0; i < samplesizeforfft; i++)
    {
        if (i < numsamples) {
            complexdata[i] = std::complex<double>(audiodata[i], 0);
        } else {
            complexdata[i] = std::complex<double>(0, 0);  // Zero-pad
        }
    }
    
    // perform frequency removal operation on only 1 second of audio 
    // for multiple seconds, loop this part 

    FFT fft;
  
    fft.Transform(complexdata);
    
 
    unsigned int binindex = (frequency2 * samplesizeforfft) / samplespersec;
    
    int range = 100;
    
    for(int i = -range; i < range; i++) {
        int bin = binindex + i;
        if (bin > 0 && bin < (int)samplesizeforfft) {
            fft.SetValues(complexdata, bin, 0.0, 0.0);
        }
    }
    

    for(int i = -range; i < range; i++) {
        int bin = samplesizeforfft - binindex + i;
        if (bin > 0 && bin < (int)samplesizeforfft) {
            fft.SetValues(complexdata, bin, 0.0, 0.0);
        }
    }

    


    fft.InverseTransform(complexdata);  
    
    for (size_t i = 0; i < numsamples; i++)
    {
        audiodata[i] = (signed short)(complexdata[i].real());
    }


    wav.writewav(argv[2], audiosize+44, audiodata, samplespersec);
    
    free(audiodata);
    return 0;
}