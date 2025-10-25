#include "RtAudio.h"
#include "fftw3.h"
#include <vector>
#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <cmath>
#include <cstdlib>
unsigned int BUFFER_FRAMES = 1024;
const unsigned int NUM_FREQ = 1;
const unsigned int FREQ_WEIGHT = 4;
const unsigned int SAMPLE_RATE = 44100;
const unsigned int BUFFER_SIZE = 88200;
const unsigned int PACKET_SIZE = 4410;
const double NOISE_FLOOR = 0.05;
const unsigned int STARTING_FREQ = 1200;
const unsigned int FREQUENCIES[] = {
    1500, 1600, 1700, 1800, 1900, 2000, 2100, 2200,
    2300, 2400, 2500, 2600, 2700, 2800, 2900, 3000,
    3100, 3200, 3300, 3400, 3500, 3600, 3700, 3800,
    3900, 4000, 4100, 4200, 4300, 4400, 4500, 4600,
    4700, 4800, 4900, 5000, 5100, 5200, 5300, 5400,
    5500, 5600, 5700, 5800, 5900, 6000, 6100, 6200,
    6300, 6400, 6500, 6600, 6700, 6800, 6900, 7000,
    7100, 7200, 7300, 7400, 7500, 7600, 7700, 7800
};// sve frekvencije za koje se skenira
const unsigned int NOISE_WINDOW = 10;
const unsigned int MAX_COUNTER = 5;
const unsigned int MIN_REPETITIONS = 3;
const unsigned int STRING_SIZE = 8;
long long TICKING_TIME = SAMPLE_RATE * STRING_SIZE;
bool EXIT = false;
bool STARTED = false;
unsigned int COUNTER = 0;
struct Waveform {
	std::vector<float> data;
	std::atomic<unsigned int> read_index = 0;
	std::atomic<unsigned int> write_index = 0;
};
struct Noise{
	double packet[NOISE_WINDOW];
	unsigned int index = 0;
};
struct Frequencies4Bit{
	unsigned int value[16][NUM_FREQ];
};
int recordingCallback(void* outputBuffer, void* inputBuffer, unsigned int nFrames,
                  	double streamTime, RtAudioStreamStatus status, void* userData) {
	if (status) {
    	std::cout << "Stream status: " << status << std::endl;
	}

	Waveform* audioData = static_cast<Waveform*>(userData);
	float* in = static_cast<float*>(inputBuffer);

	for (unsigned int i = 0; i < nFrames; ++i) {
    	audioData->data.at(audioData->write_index) = in[i];
    	audioData->write_index = (audioData->write_index + 1) % BUFFER_SIZE;
	}
	return 0;
}

Frequencies4Bit makeFreqTable(int num_frequencies,int frequency_weight){
    Frequencies4Bit rez;
    //PLACEHOLDER
if(num_frequencies == 4){
rez.value[0][0] = 1500;
rez.value[0][1] = 3100;
rez.value[0][2] = 4700;
rez.value[0][3] = 6300;
rez.value[1][0] = 1600;
rez.value[1][1] = 3200;
rez.value[1][2] = 4800;
rez.value[1][3] = 6400;
rez.value[2][0] = 1700;
rez.value[2][1] = 3300;
rez.value[2][2] = 4900;
rez.value[2][3] = 6500;
rez.value[3][0] = 1800;
rez.value[3][1] = 3400;
rez.value[3][2] = 5000;
rez.value[3][3] = 6600;
rez.value[4][0] = 1900;
rez.value[4][1] = 3500;
rez.value[4][2] = 5100;
rez.value[4][3] = 6700;
rez.value[5][0] = 2000;
rez.value[5][1] = 3600;
rez.value[5][2] = 5200;
rez.value[5][3] = 6800;
rez.value[6][0] = 2100;
rez.value[6][1] = 3700;
rez.value[6][2] = 5300;
rez.value[6][3] = 6900;
rez.value[7][0] = 2200;
rez.value[7][1] = 3800;
rez.value[7][2] = 5400;
rez.value[7][3] = 7000;
rez.value[8][0] = 2300;
rez.value[8][1] = 3900;
rez.value[8][2] = 5500;
rez.value[8][3] = 7100;
rez.value[9][0] = 2400;
rez.value[9][1] = 4000;
rez.value[9][2] = 5600;
rez.value[9][3] = 7200;
rez.value[10][0] = 2500;
rez.value[10][1] = 4100;
rez.value[10][2] = 5700;
rez.value[10][3] = 7300;
rez.value[11][0] = 2600;
rez.value[11][1] = 4200;
rez.value[11][2] = 5800;
rez.value[11][3] = 7400;
rez.value[12][0] = 2700;
rez.value[12][1] = 4300;
rez.value[12][2] = 5900;
rez.value[12][3] = 7500;
rez.value[13][0] = 2800;
rez.value[13][1] = 4400;
rez.value[13][2] = 6000;
rez.value[13][3] = 7600;
rez.value[14][0] = 2900;
rez.value[14][1] = 4500;
rez.value[14][2] = 6100;
rez.value[14][3] = 7700;
rez.value[15][0] = 3000;
rez.value[15][1] = 4600;
rez.value[15][2] = 6200;
rez.value[15][3] = 7800;}
else if (num_frequencies==2){
rez.value[0][0] = 1500;
rez.value[0][1] = 3100;
rez.value[1][0] = 1600;
rez.value[1][1] = 3200;
rez.value[2][0] = 1700;
rez.value[2][1] = 3300;
rez.value[3][0] = 1800;
rez.value[3][1] = 3400;
rez.value[4][0] = 1900;
rez.value[4][1] = 3500;
rez.value[5][0] = 2000;
rez.value[5][1] = 3600;
rez.value[6][0] = 2100;
rez.value[6][1] = 3700;
rez.value[7][0] = 2200;
rez.value[7][1] = 3800;
rez.value[8][0] = 2300;
rez.value[8][1] = 3900;
rez.value[9][0] = 2400;
rez.value[9][1] = 4000;
rez.value[10][0] = 2500;
rez.value[10][1] = 4100;
rez.value[11][0] = 2600;
rez.value[11][1] = 4200;
rez.value[12][0] = 2700;
rez.value[12][1] = 4300;
rez.value[13][0] = 2800;
rez.value[13][1] = 4400;
rez.value[14][0] = 2900;
rez.value[14][1] = 4500;
rez.value[15][0] = 3000;
rez.value[15][1] = 4600;
}
else if(num_frequencies = 1) {
rez.value[0][0] = 1500;
rez.value[1][0] = 1600;
rez.value[2][0] = 1700;
rez.value[3][0] = 1800;
rez.value[4][0] = 1900;
rez.value[5][0] = 2000;
rez.value[6][0] = 2100;
rez.value[7][0] = 2200;
rez.value[8][0] = 2300;
rez.value[9][0] = 2400;
rez.value[10][0] = 2500;
rez.value[11][0] = 2600;
rez.value[12][0] = 2700;
rez.value[13][0] = 2800;
rez.value[14][0] = 2900;
rez.value[15][0] = 3000;
}
    return rez;
    //PLACEHOLDER
}

void decodeWithWeightOfN(std::vector<std::vector<unsigned int>> freqs, int N, Frequencies4Bit freq_table){
	std::vector<bool> raw;
	unsigned int counter;
	bool lost;
	for(std::vector<unsigned int> i : freqs){
    	counter = 0;
    	for(unsigned int j : i){
            lost = true;
        	for(int k = 0;k<pow(2,N);k++){
           	 if(freq_table.value[k][counter] == j){
                    for(int l = 1 << N - 1 ; l > 0; l=l>>1){
                        raw.push_back(l & k);
                    }
                    lost = false;
					counter++;
					break;
                }
        	}
        	if(lost){
                for(int l = 1 << N - 1 ; l > 0; l=l>>1){
                        raw.push_back(false);
                    }
                    counter++;
        	}
    	}


	}
	// uradi nes sa ovim podacima apsolutno me mrzi da se time trenutno bavim radije cu citati binarno
	unsigned int br = 0;
	unsigned int ch = 0;
	for(bool i : raw){
        br++;
        ch = ch<<1;
        ch = ch | i;
        //printf("%d ",i);
        if(br==8){br = 0;char cha = static_cast<char>(ch);printf(&cha);ch =0;}
	}
	br=0;
	printf("\n");
	for(bool i : raw){
        br++;
        printf("%d",i);
        if(br>=8){printf(" ");br =0;}
	}
    exit(0);
}

void StartFFT(fftw_plan p, double* in, fftw_complex* out,std::vector<float> packet,Noise* noise,std::vector<unsigned int>* repetitions,unsigned int* starting_repetitions,std::vector<std::vector<unsigned int>>* Result) {
	for (unsigned int i = 0; i < packet.size(); ++i) {
    	in[i] = static_cast<double>(packet[i]);
	}
	unsigned int br = 0;
	fftw_execute(p);
	double amplitude,temp;
	std::vector<double> maxAmplitudes;
	unsigned int starting_bin,range = 2;
	for(unsigned int i : FREQUENCIES){
    	starting_bin = i / round(SAMPLE_RATE/PACKET_SIZE);
    	temp = 0;
    	for(unsigned int j=starting_bin - range;j<=starting_bin+range;j++){
        	amplitude = sqrt(out[j][0] * out[j][0] + out[j][1] * out[j][1]);
        	amplitude = amplitude / ((double)(PACKET_SIZE) / 2.0);
        	temp = std::max(temp,amplitude);
        	out[j][0] = 0.0;
        	out[j][1] = 0.0;
        	br++;
    	}
    	//printf("AMPLITUDE OF %d ",i);
    	//printf("= %f\n",temp);
    	maxAmplitudes.push_back(temp);
	}
	starting_bin = STARTING_FREQ / round(SAMPLE_RATE/PACKET_SIZE);
	temp = 0;
	for(unsigned int j=starting_bin - range;j<=starting_bin+range;j++){
    	amplitude = sqrt(out[j][0] * out[j][0] + out[j][1] * out[j][1]);
    	amplitude = amplitude / ((double)(PACKET_SIZE) / 2.0);
    	temp = std::max(temp,amplitude);
    	out[j][0] = 0.0;
    	out[j][1] = 0.0;
    	br++;

	}
	double mean = 0;
	unsigned int range_down = (FREQUENCIES[0] - 100)/ round(SAMPLE_RATE/PACKET_SIZE) ,range_up = (FREQUENCIES[(sizeof(FREQUENCIES)/sizeof(FREQUENCIES[0]) - 1)] + 100)/ round(SAMPLE_RATE/PACKET_SIZE);
	for(unsigned int i = range_down;i<=range_up;i++){
    	if(i!=0 && i<PACKET_SIZE / 2){
        	mean+= (sqrt(out[i][0] * out[i][0] + out[i][1] * out[i][1])/((double)(PACKET_SIZE) / 2.0));
    	}
	}
	mean/=(double)(range_up - range_down - br);
	noise->packet[noise->index] = mean;
	mean = 0;
	br = 0;
	noise->index = (noise->index + 1) % NOISE_WINDOW;
	for(int i=0;i<NOISE_WINDOW;i++){
    	//printf("MEAN  =  %f",noise->packet[i]);
    	if(noise->packet[i]!=0) {mean+=noise->packet[i];br++;}
	}
	mean/=br;
	//printf("MEAN = %f\n",mean);
	std::vector<unsigned int> freqs;
	if(!STARTED){
    	if(temp > mean + NOISE_FLOOR){
        	*starting_repetitions+=1;
        	if(*starting_repetitions >= 5){STARTED = true;*starting_repetitions = 0;printf("STARTED");}
        	printf("cuje se %d ",*starting_repetitions);
    	}
    	else{
        	*starting_repetitions = 0;
    	}
	}
	else{
        if(temp > mean + NOISE_FLOOR){
        	*starting_repetitions+=1;
        	if(*starting_repetitions >= 5){printf("ENDED ");decodeWithWeightOfN(*Result,FREQ_WEIGHT,makeFreqTable(FREQ_WEIGHT,NUM_FREQ));}
    	}
    	else{
        	*starting_repetitions = 0;
    	}
    	COUNTER++;
    	for(int i=0;i<maxAmplitudes.size();i++){
        	if(maxAmplitudes.at(i) > mean + NOISE_FLOOR){
            	printf("%d ",FREQUENCIES[i]);
            	printf("je prosao sa %f\n",maxAmplitudes.at(i));
            	repetitions->at(i)++;
        	}
    	}
	}
	if(COUNTER >= MAX_COUNTER){
    	COUNTER = 0;
    	for(unsigned int i=0;i<repetitions->size();i++){
        	if(repetitions->at(i) >= MIN_REPETITIONS){
            	freqs.push_back(FREQUENCIES[i]);
            	printf("PROSAO : %d",FREQUENCIES[i]);
        	}
        	repetitions->at(i) = 0;
    	}
	}

	Result->push_back(freqs);

	return;
}



int main() {
	std::vector<unsigned int> reps;
	std::vector<std::vector<unsigned int>> toDecode;
	for(int i=0;i<sizeof(FREQUENCIES)/sizeof(FREQUENCIES[0]);i++){reps.push_back(0);}
	unsigned int streps=0;
	RtAudio audio;
	Noise noise;
	double* in_fft;
	fftw_complex* out_fft;
	fftw_plan p;
	for(int i=0;i<NOISE_WINDOW;i++){noise.packet[i]=0;}
	if (audio.getDeviceIds().empty()) {
    	std::cerr << "No audio devices found!" << std::endl;
    	return 1;
	}
	for (unsigned int i = 135; i < 135 + 15; i++) {
    	RtAudio::DeviceInfo info;
    	try {
        	info = audio.getDeviceInfo(i);
    	} catch (std::exception ex) {
        	printf(ex.what());
        	continue;
    	}


    	std::cout << "-------------------------------------------\n";
    	std::cout << "Device ID " << i << ": " << info.name << "\n";
    	std::cout << "  Output channels: " << info.outputChannels << "\n";
    	std::cout << "  Input channels: " << info.inputChannels << "\n";
	}
	in_fft = (double*)fftw_malloc(sizeof(double) * PACKET_SIZE);
	out_fft = (fftw_complex*)fftw_malloc(sizeof(fftw_complex) * (PACKET_SIZE / 2 + 1));
	p = fftw_plan_dft_r2c_1d(PACKET_SIZE, in_fft, out_fft, FFTW_ESTIMATE);

	RtAudio::StreamParameters iParams;
	unsigned int inputDevice = audio.getDefaultInputDevice();
	unsigned int nChannels = 1;
	iParams.deviceId = inputDevice;
	iParams.nChannels = nChannels;
	iParams.firstChannel = 0;

	Waveform recordedAudio;
	recordedAudio.data.resize(BUFFER_SIZE);

	try {
    	audio.openStream(NULL, &iParams, RTAUDIO_FLOAT32, SAMPLE_RATE, &BUFFER_FRAMES, &recordingCallback, &recordedAudio);
    	audio.startStream();

    	std::cout << "Recording audio... Press Enter to stop." << std::endl;

   	while(!EXIT){
        	unsigned int current_read = recordedAudio.read_index.load();
        	unsigned int current_write = recordedAudio.write_index.load();

        	unsigned int available = 0;
        	if (current_write >= current_read) {
            	available = current_write - current_read;
        	} else {
            	available = BUFFER_SIZE - current_read + current_write;
        	}

        	if (available >= PACKET_SIZE) {
            	std::vector<float> audio_packet(PACKET_SIZE);
            	for (unsigned int i = 0; i < PACKET_SIZE; ++i) {
                	unsigned int read_pos = (current_read + i) % BUFFER_SIZE;
                	audio_packet[i] = recordedAudio.data.at(read_pos);
            	}

            	std::thread t(StartFFT, p, in_fft, out_fft, audio_packet,&noise,&reps,&streps,&toDecode);
            	t.detach();

            	std::cout << "Read a packet of " << PACKET_SIZE << " frames." << std::endl;

            	recordedAudio.read_index.store((current_read + PACKET_SIZE) % BUFFER_SIZE);
        	}
        	std::this_thread::sleep_for(std::chrono::milliseconds(1));
    	}

    	std::cin.get();
    	std::cout << "Recording stopped." << std::endl;

    	audio.stopStream();
    	audio.closeStream();
    	fftw_destroy_plan(p);
    	fftw_free(in_fft);
    	fftw_free(out_fft);

	} catch (const std::exception &e) {
    	std::cerr << "Stream error: " << e.what() << std::endl;
    	return 1;
	}

	return 0;
}





