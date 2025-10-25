#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <vector>
#include "RtAudio.h"

const unsigned int SAMPLE_RATE = 44100;
unsigned int BUFFER_FRAMES = 256;
const float AMPLITUDE = 0.8;
const unsigned int FADE_DURATION = 1024;
const unsigned int STARTING_FREQ = 1200;
const unsigned int FREQS1[] = {1500, 1600, 1700, 1800, 1900, 2000, 2100, 2200, 2300, 2400, 2500, 2600, 2700, 2800, 2900, 3000};
const unsigned int FREQS2[] = {3100, 3200, 3300, 3400, 3500, 3600, 3700, 3800, 3900, 4000, 4100, 4200, 4300, 4400, 4500, 4600};
const unsigned int FREQS3[] = {4700, 4800, 4900, 5000, 5100, 5200, 5300, 5400, 5500, 5600, 5700, 5800, 5900, 6000, 6100, 6200};
const unsigned int FREQS4[] = {6300, 6400, 6500, 6600, 6700, 6800, 6900, 7000, 7100, 7200, 7300, 7400, 7500, 7600, 7700, 7800};
/////
const unsigned int FREQS_DENSITY_TEST50[] = {1500,1550,1600,1650,1700,1750,1800,1850,1900,1950};
const unsigned int FREQS_DENSITY_TEST20[] = {1500,1520,1540,1560,1580,1600,1620,1640,1660,1680};
const unsigned int FREQS_DENSITY_TEST10[] = {1500,1510,1520,1530,1540,1550,1560,1570,1580,1590};
const unsigned int FREQS_NUM_TEST10[] = {1500, 1550, 1600, 1650, 1700, 1750, 1800, 1850, 1900, 1950};
const unsigned int FREQS_NUM_TEST50[] = {1500, 1550, 1600, 1650, 1700, 1750, 1800, 1850, 1900, 1950, 2000, 2050, 2100, 2150, 2200, 2250, 2300, 2350, 2400, 2450, 2500, 2550, 2600, 2650, 2700, 2750, 2800, 2850, 2900, 2950, 3000, 3050, 3100, 3150, 3200, 3250, 3300, 3350, 3400, 3450, 3500, 3550, 3600, 3650, 3700, 3750, 3800, 3850, 3900, 3950};
const unsigned int FREQS_NUM_TEST100[] = {1500,1550,1600,1650,1700,1750,1800,1850,1900,1950,2000,2050,2100,2150,2200,2250,2300,2350,2400,2450,2500,2550,2600,2650,2700,2750,2800,2850,2900,2950,3000,3050,3100,3150,3200,3250,3300,3350,3400,3450,3500,3550,3600,3650,3700,3750,3800,3850,3900,3950,4000,4050,4100,4150,4200,4250,4300,4350,4400,4450,4500,4550,4600,4650,4700,4750,4800,4850,4900,4950,5000,5050,5100,5150,5200,5250,5300,5350,5400,5450,5500,5550,5600,5650,5700,5750,5800,5850,5900,5950,6000,6050,6100,6150,6200,6250,6300,6350,6400,6450};
/////////////////////////////////////////////////////////////////////////////////////////////////////////////
const unsigned int FREQS2BIT1[] = {1500,1700,1900,2100};
const unsigned int FREQS2BIT2[] = {2500,2700,2900,3100};
const unsigned int FREQS2BIT3[] = {3500,3700,3900,4100};
const unsigned int FREQS2BIT4[] = {4500,4700,4900,5100};
const int FREQUENCIES[] = {1500,1800,2100,2400}; //velicina niza mora biti od stepen 2, maksimalno 8
float SINE_TIME = 0.5;
const std::string CODES[] = {
        "H#q?z+7]",
        "w5P!8}sK",
        "^$2j*bF&",
        "rY@d_Lg4",
        "9M<}x`C-",
        "/O\"a;!p1",
        "uT3W#@c(",
        "=B7z~k_5",
        "%&R>v(j6",
        "n^X]Q|e*"
    };
struct Waveform {
    std::vector<float> data;
    unsigned int phase = 0;
    bool done = false;
};

int audioCallback(void *outputBuffer, void *, unsigned int nBufferFrames,
                  double, RtAudioStreamStatus, void *userData) {
    float *buffer = static_cast<float *>(outputBuffer);
    Waveform *data = static_cast<Waveform *>(userData);
    int len = data->data.size();
    for (unsigned int i = 0; i < nBufferFrames; ++i) {
        if(data->phase >= len) {
            data->done = true;
            break;
        }
        buffer[i] = data->data.at(data->phase);
        data->phase++;
    }

    return data->done ? 1 : 0;
}

Waveform generateCosine(float Frequency,float Time){
    Waveform dataTemp;
    float coef = 0,delta = 1.0 / ((float)FADE_DURATION-1);
    for(int i=0;i<FADE_DURATION;i++){
        dataTemp.data.push_back((coef+(delta*i))*AMPLITUDE * (float) cos( ((double)i/(double)SAMPLE_RATE) * M_PI * 2.0 * (float)Frequency ));
    }
    for(int i=FADE_DURATION; i<floor(SAMPLE_RATE*Time) - FADE_DURATION; i++ )
    {
        dataTemp.data.push_back(AMPLITUDE * (float) cos( ((double)i/(double)SAMPLE_RATE) * M_PI * 2.0 * (float)Frequency ));
    }
    coef = 1;
    delta = 1.0 / ((float)FADE_DURATION-1);
    int counter = 0;
    for(int i=floor(SAMPLE_RATE*Time) - FADE_DURATION;i<floor(SAMPLE_RATE*Time);i++){
        counter++;
        dataTemp.data.push_back((coef-(delta*counter))*AMPLITUDE * (float) cos( ((double)i/(double)SAMPLE_RATE) * M_PI * 2.0 * (float)Frequency ));
    }
    return dataTemp;
}

Waveform mixCosines(Waveform data1,Waveform data2){
    Waveform Result;
    int maxI = std::min(data1.data.size(),data2.data.size());
    for(int i=0; i<maxI; i++ )
    {
        Result.data.push_back(data1.data.at(i) + data2.data.at(i));
    }
    return Result;
}

Waveform normalizeWave(Waveform data,int numFrequencies){
    Waveform Result;
    for(float i : data.data)
    {
        Result.data.push_back(i * (1.0/(float)numFrequencies));
    }
    return Result;
}

Waveform mixFrequenciesInVector(std::vector<int> frequencies){
    bool mix = false;
    Waveform data;
    for(int i : frequencies){
        if(mix){
            data = mixCosines(data,generateCosine(i,SINE_TIME));
        }
        else{data = generateCosine(i,SINE_TIME);mix=true;
        }
    }
    data = normalizeWave(data,frequencies.size());
    return data;
}

Waveform playAllFromArray(){
    Waveform temp;
    Waveform Result;
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    for(unsigned int i : FREQS_DENSITY_TEST10 /* niz koji pustamo - stavio bih da je argument funkcije ali sam u zurbi*/){
        temp = generateCosine(i,SINE_TIME);
        Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    }
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    return Result;
}

Waveform translateCodeToFrequencies4BitWeight1Freq(std::string code){
    std::vector<int> Freq;
    Waveform temp;
    Waveform Result;
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    int mask0 = 15 << 4;
    int mask,package,k0;
    for(int i=0;i<code.length();i++){
        mask = mask0;
        package = code[i] & mask;
        Freq.push_back(FREQS1[package >> 4]);
        temp = mixFrequenciesInVector(Freq);
        Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
        Freq.clear();
        printf("FREQ1 : %d",package >> 4);
        mask = mask >> 4;
        package = code[i] & mask;
        Freq.push_back(FREQS1[package]);
        printf("FREQ1 : %d\n",package);
        temp = mixFrequenciesInVector(Freq);
        Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
        Freq.clear();
        }
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());

    return Result;
}

Waveform translateCodeToFrequencies4BitWeight(std::string code){
    std::vector<int> Freq;
    Waveform temp;
    Waveform Result;
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    int mask0 = 15 << 4;
    int mask,package,k0;
    for(int i=0;i<code.length();i++){
        mask = mask0;
        package = code[i] & mask;
        Freq.push_back(FREQS1[package >> 4]);
        printf("FREQ1 : %d",package >> 4);
        mask = mask >> 4;
        package = code[i] & mask;
        Freq.push_back(FREQS2[package]);
        printf("FREQ2 : %d\n",package);
        temp = mixFrequenciesInVector(Freq);
        Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
        Freq.clear();
        }
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());

    return Result;
}

Waveform translateCodeToFrequencies2BitWeight4Freqs(std::string code){
    std::vector<int> Freq;
    Waveform temp;
    Waveform Result;
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    int mask0 = 3 << 6;
    int mask,package,k0;
    for(int i=0;i<code.length();i++){
        mask = mask0;
        package = code[i] & mask;
        Freq.push_back(FREQS2BIT1[package >> 6]);
        printf("FREQ1 : %d",package >> 6);
        mask = mask >> 2;
        package = code[i] & mask;
        Freq.push_back(FREQS2BIT2[package >> 4]);
        printf("FREQ2 : %d\n",package >> 4);
        mask = mask >> 2;
        package = code[i] & mask;
        Freq.push_back(FREQS2BIT3[package >> 2]);
        printf("FREQ3 : %d\n",package >> 2);
        mask = mask >> 2;
        package = code[i] & mask;
        Freq.push_back(FREQS2BIT4[package]);
        printf("FREQ4 : %d\n",package);
        temp = mixFrequenciesInVector(Freq);
        Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
        Freq.clear();
        }
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());

    return Result;
}

Waveform translateCodeToFrequencies4BitWeight4Freqs(std::string code){
    std::vector<int> Freq;
    Waveform temp;
    Waveform Result;
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    int mask0 = 15 << 4;
    int mask,package,k0;
    for(int i=0;i<code.length();i+=2){
        mask = mask0;
        package = code[i] & mask;
        Freq.push_back(FREQS1[package >> 4]);
        printf("FREQ1 : %d",package >> 4);
        mask = mask >> 4;
        package = code[i] & mask;
        Freq.push_back(FREQS2[package]);
        printf("FREQ2 : %d\n",package);
        //Step 2
        mask = mask0;
        package = code[i+1] & mask;
        Freq.push_back(FREQS3[package >> 4]);
        printf("FREQ3 : %d",package >> 4);
        mask = mask >> 4;
        package = code[i+1] & mask;
        Freq.push_back(FREQS4[package]);
        printf("FREQ4 : %d\n",package);
        temp = mixFrequenciesInVector(Freq);
        Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
        Freq.clear();
        }
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());

    return Result;
}

Waveform translateCodeToFrequencies1BitWeight(std::string code){
    std::vector<int> Freq;
    int numFrequencies = sizeof(FREQUENCIES) / sizeof(FREQUENCIES[0]);
    Waveform temp;
    Waveform Result;
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    int mask0 = exp2(numFrequencies) - 1;
    int mask,package,k0;
    for(int i=0;i<code.length();i++){
        mask = mask0;
        for(int j=0;j<8/numFrequencies;j++){
            package = code[i] & mask;
            k0 =j*numFrequencies;
            printf("Package : %d",package);
            for(int k=k0;k<(j+1)*numFrequencies;k++){
                printf("K : %d",k);
                if((package & (1 << k)) == 1 << k){
                    Freq.push_back(FREQUENCIES[k-k0]);
                    printf("Frekvencija : %d/n",FREQUENCIES[k-k0]);
                }
            }
            mask = mask << numFrequencies;
            temp = mixFrequenciesInVector(Freq);
            Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
            Freq.clear();
        }
    }
    temp = generateCosine(STARTING_FREQ,SINE_TIME);
    Result.data.insert(Result.data.end(),temp.data.begin(),temp.data.end());
    return Result;

}



void play(std::string code) {
    RtAudio dac(RtAudio::LINUX_PULSE);
    if (dac.getDeviceCount() < 1) {
        std::cerr << "No audio devices found!\n";
        exit(1);
    }

    Waveform data;
    data = translateCodeToFrequencies4BitWeight1Freq(code);
    //data = playAllFromArray();
    RtAudio::StreamParameters params;
    params.deviceId = dac.getDefaultOutputDevice();
    params.nChannels = 1;
    params.firstChannel = 0;

    try {
        dac.openStream(&params, nullptr, RTAUDIO_FLOAT32, SAMPLE_RATE, &BUFFER_FRAMES, &audioCallback, &data);
        dac.startStream();

        while (dac.isStreamRunning()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        dac.closeStream();
    } catch (const std::exception &e) {
        std::cerr << "Stream error: " << e.what() << std::endl;
        exit(1);
    }
}

int main() {
    std::cout << "Playing 200 Hz..." << std::endl;
    play("Hello");

    std::cout << "Done." << std::endl;
    return 0;
}


