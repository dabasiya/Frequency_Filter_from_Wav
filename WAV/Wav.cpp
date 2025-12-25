#include "Wav.h"


void Wav::writewav(const char* filename, unsigned int size, signed short *data, int samplepersecond) {
    WavFile file;

    memcpy(&file.ChunkID,"RIFF",4);
    file.FileSize = size - 8;  
    memcpy(&file.Format,"WAVE",4);
    memcpy(&file.SubChunk1ID,"fmt ",4);
    file.SubChunk1Size = 16;
    file.AudioFormat = 1;
    file.NumChannels = 1;  
    file.SampleRate = samplepersecond;
    file.BitsPerSample = 16;
    file.BlockAlign = (file.NumChannels * file.BitsPerSample) / 8;  
    file.ByteRate = (file.SampleRate * file.BitsPerSample * file.NumChannels) / 8;
    memcpy(&file.SubChunk2ID,"data",4);
    file.SubChunk2Size = size - 44;  

   

    FILE *fp = fopen(filename,"wb");
    if (fp == nullptr) {
        fprintf(stderr, "Error: Cannot open file for writing: %s\n", filename);
        return;
    }
    if (fwrite(&file,44,1,fp) != 1) {
        fprintf(stderr, "Error: Failed to write WAV header\n");
        fclose(fp);
        return;
    }
    if (fwrite(data,size-44,1,fp) != 1) {
        fprintf(stderr, "Error: Failed to write audio data\n");
        fclose(fp);
        return;
    }
    fclose(fp);
}

signed short* Wav::readwavdata(const char* filename) {
    FILE* fp = fopen(filename,"rb");
    if (fp == nullptr) {
        fprintf(stderr, "Error: Cannot open file for reading: %s\n", filename);
        return nullptr;
    }

    
    fseek(fp, 0, SEEK_END);
    long filesize = ftell(fp);
    fseek(fp, 44, SEEK_SET);  
    

    int actualdatasize = filesize - 44;
    if (actualdatasize <= 0) {
        fprintf(stderr, "Error: Invalid file size: %ld\n", filesize);
        fclose(fp);
        return nullptr;
    }

    fprintf(stdout, "Debug: Reading %d bytes of actual audio data\n", actualdatasize);
    
    signed short* data = (signed short*)malloc(actualdatasize);
    if (data == nullptr) {
        fprintf(stderr, "Error: Memory allocation failed for %d bytes\n", actualdatasize);
        fclose(fp);
        return nullptr;
    }

    size_t bytesread = fread(data, 1, actualdatasize, fp);
    
    if (bytesread != (size_t)actualdatasize) {
        fprintf(stderr, "Error: Failed to read audio data (read %zu, expected %d)\n", bytesread, actualdatasize);
        free(data);
        fclose(fp);
        return nullptr;
    }
    fclose(fp);
    return data;
}

int Wav::wavdatasize(const char* filename) {
    FILE* fp = fopen(filename,"rb");

    
    int size = 0;
    fseek(fp,40,0);
    fread(&size,4,1,fp);
    fclose(fp);
    return size;
}

int Wav::getsamplepersecond(const char* filename) {
    FILE* fp = fopen(filename,"rb");

    int count = 0;
    fseek(fp,24,0);
    fread(&count,4,1,fp);
    fclose(fp);
    return count;
}

unsigned int Wav::getsamplesizeforfft(unsigned int m) {
    unsigned int n = 1;
    while(n < m) {
        n = n << 1;
    }
    return n;
}