#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "branchPredictor.h"
#include <iostream>
#include <map>
#include <cmath>

void branchPredictor::hybridPrediction(unsigned long int addr, std::string takenInput, int count)
{

    numPredictHybrid++;

    bimodalPrediction(addr, takenInput, count, 1);
    globalSharePrediction(addr, takenInput, count, 1);

    unsigned long int index = ((1 << k) - 1) & (addr >> 2);

    auto itr = chooserTable.find(index);
    std::string taken;

    if (itr->second >= 2)
    {
        taken = takenG;

        if (takenInput == "t" && predictTableMapG[indexG] < 3)
        {
            predictTableMapG[indexG]++;
        }
        else if (takenInput == "n")
        {
            if (predictTableMapG[indexG] > 0)
            {
                predictTableMapG[indexG]--;
            }
        }
    }
    else
    {
        taken = takenB;

        if (takenInput == "t" && predictTableMap[indexB] < 3)
        { // Add Check to make sure it does not go below 0 or above 3
            predictTableMap[indexB]++;
        }
        else if (takenInput == "n")
        {
            if (predictTableMap[indexB] > 0)
            {
                predictTableMap[indexB]--;
            }
        }
    }

    globalHistoryRegister.pop_front();
    globalHistoryRegister.push_back((takenInput == "t") ? 1 : 0);

    if ((takenInput == takenG && takenInput != takenB) && chooserTable[index] < 3)
    {
        chooserTable[index]++;
    }
    else if ((takenInput != takenG && takenInput == takenB))
    {
        if (chooserTable[index] > 0)
        {
            chooserTable[index]--;
        }
    }

    if (takenInput != taken)
    {
        misHybrid++;
    }
}

void branchPredictor::globalSharePrediction(unsigned long int addr, std::string takenInput, int count, bool h)
{

    numOfPrediction++;

    unsigned long int mIndex = ((1 << m) - 1) & (addr >> 2);
    unsigned long int nIndex = (mIndex >> (m - n)) << (m - n);

    // Convert globalHistoryRegister to INT

    int globalSum = 0;
    for (int i = 0; i < n; i++)
    {
        if (globalHistoryRegister[i] == 1)
        {
            globalSum += pow(2, i);
        }
    }
    // XOR them together

    unsigned long int realIndex = ((globalSum) << (m - n)) ^ nIndex;
    unsigned long int newM = mIndex & ((unsigned long int)pow(2, m) - 1) >> n;
    unsigned long int index = newM | realIndex;

    setIndexG(index);

    // printf("%d\n", index);
    auto itr = predictTableMapG.find(index);

    std::string taken;
    // numOfPrediction++;

    if (itr->second >= 2)
    {
        taken = "t";
        takenG = "t";
    }
    else
    {
        taken = "n";
        takenG = "n";
    }

    if (h != 1)
    {
        if (taken != takenInput) // Why is it over counting
        {
            misprediction++;
        }

        if (takenInput == "t" && predictTableMapG[index] < 3)
        { // Add Check to make sure it does not go below 0 or above 3
            predictTableMapG[index]++;
        }
        else if (takenInput == "n")
        {
            if (predictTableMapG[index] > 0)
            {
                predictTableMapG[index]--;
            }
        }

        globalHistoryRegister.pop_front();
        globalHistoryRegister.push_back((takenInput == "t") ? 1 : 0);
    }
}

void branchPredictor::initializeGMap()
{
    int setAmount = pow(2, m);

    for (int i = 0; i < setAmount; i++)
    {

        predictTableMapG[i] = 2;
    }
}

void branchPredictor::initializeChooser()
{
    int setAmount = pow(2, k);

    for (int i = 0; i < setAmount; i++)
    {
        chooserTable[i] = 1;
    }
}

void branchPredictor::initializeGHR()
{
    for (int i = 0; i < n; i++)
    {
        globalHistoryRegister.push_back(0);
    }
}

void branchPredictor::initializeMap()
{
    int setAmount = pow(2, m2);

    for (int i = 0; i < setAmount; i++)
    {
        predictTableMap[i] = 2;
    }
}

void branchPredictor::printHybrid()
{
    printf("OUTPUT\n");

    printf("number of predictions: %d\n", numPredictHybrid);
    printf("number of mispredictions: %d\n", misHybrid);

    double misPredictionRate = ((double)misHybrid / (double)numPredictHybrid);

    printf("misprediction rate:       %.2f%\n", misPredictionRate * 100);

    printf("FINAL CHOOSER CONTENTS\n");
    for (auto &k : chooserTable)
    {
        printf("%d  %d\n", k.first, k.second);
    }
}

void branchPredictor::printgsharePrediction(bool h)
{

    if (h != 1)
    {
        printf("OUTPUT\n");

        printf("number of predictions: %d\n", numOfPrediction);
        printf("number of mispredictions: %d\n", misprediction);

        double misPredictionRate = ((double)misprediction / (double)numOfPrediction);

        printf("misprediction rate:       %.2f%\n", misPredictionRate * 100);
    }

    printf("FINAL Gshare CONTENTS\n");
    for (auto &k : predictTableMapG)
    {
        printf("%d  %d\n", k.first, k.second);
    }
}

void branchPredictor::printbimodalPrediction(bool h)
{

    if (h != 1)
    {
        printf("OUTPUT\n");

        printf("number of predictions: %d\n", numOfPrediction);
        printf("number of mispredictions: %d\n", misprediction);

        double misPredictionRate = ((double)misprediction / (double)numOfPrediction);

        printf("misprediction rate:       %.2f%\n", misPredictionRate * 100);
    }

    printf("FINAL BIMODAL CONTENTS\n");
    for (auto &k : predictTableMap)
    {
        printf("%d  %d\n", k.first, k.second);
    }
}

void branchPredictor::bimodalPrediction(unsigned long int addr, std::string takenInput, int count, bool h)
{

    unsigned long int index = ((1 << m2) - 1) & (addr >> 2);
    numOfPrediction++;

    if (predictTableMap.find(index) == predictTableMap.end())
    {
        predictTableMap[index] = 2;
    }

    setIndexB(index);

    auto itr = predictTableMap.find(index);

    std::string taken;
    // numOfPrediction++;

    if (itr->second >= 2)
    {
        taken = "t";
        takenB = "t";
    }
    else
    {
        taken = "n";
        takenB = "n";
    }

    if (h != 1)
    {
        if (taken != takenInput) // Why is it over counting
        {
            misprediction++;
        }

        if (takenInput == "t" && predictTableMap[index] < 3)
        { // Add Check to make sure it does not go below 0 or above 3
            predictTableMap[index]++;
        }
        else if (takenInput == "n")
        {
            if (predictTableMap[index] > 0)
            {
                predictTableMap[index]--;
            }
        }
    }
}