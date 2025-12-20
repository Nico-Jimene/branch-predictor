#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "branchPredictor.h"
#include <iostream>
#include <map>
#include <cmath>

int main(int argc, char *argv[])
{
    FILE *fp;
    bpInputs bp;
    char *trace;
    char outcome;
    unsigned long int addr;

    char str[2];

    branchPredictor predictTable;
    bool bimodal = false;
    bool gshare = false;
    bool hybrid = false;

    if (strcmp(argv[1], "bimodal") == 0) // Bimodal
    {
        bp.m2 = strtoul(argv[2], NULL, 10);
        trace = argv[3];

        predictTable.setM2(bp.m2);
        predictTable.initializeMap();
        bimodal = true;

        printf("COMMAND\n%s %s %lu %s\n", argv[0], argv[1], bp.m2, trace);
    }
    else if (strcmp(argv[1], "gshare") == 0) // Gshare
    {

        bp.m1 = strtoul(argv[2], NULL, 10);
        bp.n = strtoul(argv[3], NULL, 10);
        trace = argv[4];

        predictTable.setN(bp.n);
        predictTable.setM(bp.m1);
        predictTable.initializeGHR();
        predictTable.initializeGMap();

        gshare = true;

        printf("COMMAND\n%s %s %lu %lu %s\n", argv[0], argv[1], bp.m1, bp.n, trace);
    }
    else if (strcmp(argv[1], "hybrid") == 0) // Hybrid
    {

        bp.k = strtoul(argv[2], NULL, 10);
        bp.m1 = strtoul(argv[3], NULL, 10);
        bp.n = strtoul(argv[4], NULL, 10);
        bp.m2 = strtoul(argv[5], NULL, 10);
        trace = argv[6];

        predictTable.setK(bp.k);
        predictTable.setM(bp.m1);
        predictTable.setM2(bp.m2);
        predictTable.setN(bp.n);
        predictTable.initializeChooser();
        predictTable.initializeGMap();
        predictTable.initializeGHR();
        predictTable.initializeMap();

        hybrid = true;

        printf("COMMAND\n%s %s %lu %lu %lu %lu %s\n", argv[0], argv[1], bp.k, bp.m1, bp.n, bp.m2, trace);
    }
    fp = fopen(trace, "r");
    int count = 0;
    while (fscanf(fp, "%lx %s", &addr, str) != EOF)
    {

        outcome = str[0];

        if (bimodal)
        {
            predictTable.bimodalPrediction(addr, str, count, 0);
        }
        else if (gshare)
        {
            predictTable.globalSharePrediction(addr, str, count, 0);
        }
        else if (hybrid)
        {
            predictTable.hybridPrediction(addr, str, count);
        }
        count++;
    }

    if (bimodal)
    {
        predictTable.printbimodalPrediction(0);
    }
    else if (gshare)
    {
        predictTable.printgsharePrediction(0);
    }
    else if (hybrid)
    {
        predictTable.printHybrid();
        predictTable.printgsharePrediction(1);
        predictTable.printbimodalPrediction(1);
    }

    fclose(fp);

    return 0;
}