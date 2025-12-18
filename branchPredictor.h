#ifndef BRANCH_PREDICTOR_H
#define BRANCH_PREDICTOR_H
#include <map>
#include <string>
#include <vector>
#include <deque>

struct bpInputs
{
    unsigned long int k;
    unsigned long int m1;
    unsigned long int m2;
    unsigned long int n;
};

class branchPredictor
{
public:
    void bimodalPrediction(unsigned long int addr, std::string takenInput, int count, bool h);
    void printbimodalPrediction(bool h);

    void globalSharePrediction(unsigned long int addr, std::string takenInput, int count, bool h);
    void printgsharePrediction(bool h);

    void hybridPrediction(unsigned long int addr, std::string takenInput, int count);
    void printHybrid();

    void initializeMap();
    void initializeGHR();
    void initializeChooser();
    void initializeGMap();

    void setM2(int M2)
    {
        m2 = M2;
    }

    void setM(int M)
    {
        m = M;
    }

    void setN(int N)
    {
        n = N;
    }

    void setK(int K)
    {
        k = K;
    }

    void setIndexB(unsigned long int val)
    {
        indexB = val;
    }

    void setIndexG(unsigned long int val2)
    {
        indexG = val2;
    }

    int getmisprediction() { return misprediction; }
    int getnumOfPrediction() { return numOfPrediction; }

private:
    std::map<unsigned long int, int> predictTableMap;
    std::map<unsigned long int, int> predictTableMapG;
    std::deque<int> globalHistoryRegister;
    std::map<unsigned long int, int> chooserTable;

    std::string takenG;
    std::string takenB;

    int misprediction = 0;
    int numOfPrediction = 0;

    int misHybrid = 0;
    int numPredictHybrid = 0;

    unsigned long int indexB;
    unsigned long int indexG;

    int m;
    int m2;
    int n;
    int k;
};

#endif