#pragma once

#include <iostream>
#include <vector>
#include <cstdint> //For uint8_t type
#include <string>

#include "scoring.h"
#include "theMatrix.h"
#include "../Database/CsvLogger.h"

class AIgorithm {

private:
	
	int numInRun;
	bool single;
	theMatrix myNueralNetwork = theMatrix();
	scoring myScore = scoring(); //may need to change to public, depends on if we can put the logic in ai or not
	std::string dataFile = "Database/runData.csv"; //Filepathing for this apparently starts in the same folder as SMKAI.cpp


	//0 = Main Menu When First Starting, 127 = Opening of Race, 133 = End of Race
	int raceState = 0;
	//Active Race Values
	bool tooLongFlag = false;
	bool noLivesFlag = false;
	int lap = 0;
	int myCheckPoint = 0;
	int coins = 0;
	int prevRaceScore = 0;
	int track = 0;
	int trackTime; //sec

	//For Storage Sorting
	double scoreRate = 0.0;
	int totalScore = 0;


	//Only Needed By AIgorithm
	void trackCompleted(uint8_t*);



public:

	AIgorithm(); //Default
	AIgorithm(int); //For Numerous AI at Once


	bool inARace(uint8_t*);
	//Add a Reset Function for When Race Begins or When Race Ends

	int aiButtonChoice(const std::vector<float>&);

	void updates(uint8_t*);
	void raceReset(uint8_t*);
	void aiFeedback(uint8_t*); //Gemini mentioned
	bool endMe();
	std::string getPrintOut();

	void closeLog();

};