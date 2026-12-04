#pragma once

#include <vector>
#include <iterator>
#include <algorithm>
#include <iostream>
#include <string>
#include <cmath>
//For Mistakes and No Prev Data
#include<random>
#include<ctime>

class theMatrix {

private:

	std::vector<float> inputControl; //32x32 Matrix

	//Might Want to change 8x4 to 6x6 and 8x3 to 6x4
	//Weight Vectors are 3x3
	//Might Need Different Weight Vectors for Different Races
	std::vector<float> toL1;	//32 to 16 Weights
	std::vector<float> layer1;	//16x16 Matrix
	std::vector<float> toL2;	//16 to 8 Weights
	std::vector<float> layer2;	//8x8 Matrix
	std::vector<float> toL3;	//8 to 4 Weights
	std::vector<float> layer3;	//8x4 Matrix

	std::vector<float> toOut;			//4 to 3 Weights
	std::vector<float> buttonBias;		//Set a Bias to Which Buttons to Press (Would be Something a Person Knows)
	std::vector<float> outputControl;	//8x3 Matrix


	std::mt19937 weightGenerator{ (unsigned int)time(0) };
	std::uniform_real_distribution<float> weightRange{ -0.5, 0.5 };


	float buttonBiasMax = 0.001; //Keep the Bias for Buttons Low


	std::vector<int> recentSelectionHistory;

	std::vector<float> recentW1View; //Gemini Suggested
	std::vector<float> recentW2View;
	std::vector<float> recentW3View;
	std::vector<float> recentWOutView;


	void convertTo16(); //Conversion From 32x32 to 16x16 (needs added activation)
	void convertTo8();	//Conversion From 16x16 to 8x8 (needs added activation)
	void convertTo4();	//Conversion From 8x8 to 8x4 (needs added activation)
	void convertTo3();	//Conversion From 8x4 to 8x3

	void addW1View(float, int); //Gmini Suggested
	void addW2View(float, int);
	void addW3View(float, int);
	void addWOutView(float, int);

	int choice();

	void vectorUpdateWeights(std::vector<float>&, std::vector<float>&, float, int);

	float doubleSigmoid(float);
	float sigmoid(float); //Gemini Suggested

	void clearWeightViews();

public:

	theMatrix();

	int process(const std::vector<float>&);
	void updateWeights(int, double);
	std::string getBiasWeights();
	void setWeights(const std::vector<float>&, //l1
		const std::vector<float>&, //l2
		const std::vector<float>&, //l3
		const std::vector<float>&, //out
		const std::vector<float>&); //bias

};