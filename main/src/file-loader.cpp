#include <string>
#include <iostream>
#include <vector>

#include <fstream>
#ifndef WAVFLIE
#include "audio/models/wav-file.cpp"
#endif

class FileLoader {
    public:
    FileLoader() {

    }
    WavFile* load(string fileName) {

        cout << fileName << endl;

        int sampleRate;
        Segment audio[5];

        std::ifstream file(fileName, ios::in);
        if (!file.is_open()) {
            std::cerr << "Error opening file!" << std::endl;
        }
        std::cout << "file opened" << endl;

        char* ChunkId = readString(file, 4);
        std::cout << "ChunkId: " << ChunkId << endl;
        free(ChunkId); //RIFF

        long long ChunkSize = readNum(file, 4);
        std::cout << "ChunkSize: " << ChunkSize << endl;

        char* Format = readString(file, 4);
        std::cout << "Format: " << Format << endl;
        free(Format); //WAV

        char* SubChunk1Id = readString(file, 4);
        std::cout << "SubChunk1Id: " << SubChunk1Id << endl;
        free(SubChunk1Id);

        long long SubChunk1Size = readNum(file, 4);
        std::cout << "SubChunk1Size: " << SubChunk1Size << endl;

        long long AudioFormat = readNum(file, 2);
        std::cout << "AudioFormat: " << AudioFormat << endl;

        long long NumChannels = readNum(file, 2);
        std::cout << "NumChannels: " << NumChannels << endl;

        long long SampleRate = readNum(file, 4);
        std::cout << "SampleRate: " << SampleRate << endl;

        long long ByteRate = readNum(file, 4);
        std::cout << "ByteRate: " << ByteRate << endl;

        long long BlockAlign = readNum(file, 2);
        std::cout << "BlockAlign: " << BlockAlign << endl;

        long long BitsPerSample = readNum(file, 2);
        std::cout << "BitsPerSample: " << BitsPerSample << endl;

        char* SubChunk2Id = readString(file, 4);
        std::cout << "SubChunk2Id: " << SubChunk2Id << endl;
        free(SubChunk2Id);

        long long SubChunk2Size = readNum(file, 4);
        std::cout << "SubChunk2Size: " << SubChunk2Size << endl;

        int pulse_code_modulations[10000] = { 0 };
        for (int i = 0; i < 10000; i++) {
            int modulation = readNum(file, 2);//2 bytes of audio data
            pulse_code_modulations[i] = modulation;
        }
        
        for (int j = 0; j < 10000; j+=1000) {
            std::cout << "pulse_code_modulations[" << j << "-" << (j+50) <<"]" << std::endl;
            for (int i = 0; i <= 50; i++) {
                std::cout << pulse_code_modulations[j+i] << " ";
            }
            std::cout << std::endl;
            std::cout << std::endl;
        } // there's some non-zero data in the range of 9000-9050, this might be when my voice starts speaking

        std::cout << "read failed?: " << file.fail() << std::endl;

        file.close();

        return new WavFile {fileName, (int) BitsPerSample};
    }

    char* readString(std::ifstream& file, int numBytes) {
        char* result = (char*)malloc((numBytes+1) * sizeof(char));
        file.read(result, numBytes);
        result[numBytes] = 0;
        return result;
    }

    // little endian (bytes reversed in order)
    long long readNum(std::ifstream& file, int numBytes) {
        char raw[numBytes];
        file.read(raw, numBytes);
        long long recoveredValue = 0;
        for (int i = numBytes-1; i >= 0; i--)
        {
            int byteVal = (raw[i]) << (8 * i); // doesn't work for signed (negative) values
            recoveredValue += byteVal;
        }
        return recoveredValue;
    }
};