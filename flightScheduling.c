#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#include "list.h"
#include "queue.h"

// To parse input from program arguments
void parseInput(char **, int *, int *, int *, int *);

// To initialise, create and populate the flight list with random flight data
List createFlightList(int, int, int);

//To initialise queue of the arrived flights and runway availability data
int* initialiseSimulator(Queue*, int);

//Adds the arrived flight into the priority queue
void newFlight(Flight*, Queue);

//Randomly assign an available runway to the flight
void serveFlight(Flight*, int*, int);

//Print the statistical data of the simulation run
void reportStatistics(List, int, int, int);

//Clear dynamically allocated memories
void exitFromTheSimulation(List, Queue, int *);

int randomRunway(int numberOfRunways, int *runways);
int anyFreeRunway(int numberOfRunways, int *runways);

int main(int argc, char *argv[])
{
    //To be completed
    if (argc != 5) {
        printf("Argument format: noOfFlights noOfRunways maxReadyTime maxServiceTime\n");
        return 1;
    }

    srand(time(NULL));

    int noOfFlights, noOfRunways, maxReadyTime, maxServiceTime;
    parseInput(argv, &noOfFlights, &noOfRunways, &maxReadyTime, &maxServiceTime);

    Queue pq;
    int *runways = initialiseSimulator(&pq, noOfRunways);

    List flightList = createFlightList(noOfFlights, maxReadyTime, maxServiceTime);
    List resultList = CreateList();

    int time = 0;

    int *runwayFinishTimes = calloc(noOfRunways + 1, sizeof(int));

    //Main Loop
    while (!IsEmptyList(flightList) || !IsEmptyQueue(pq) || anyFreeRunway(noOfRunways, runways) == 0) {

        //Find the earliest time a runway becomes free
        int minRunwayFinishTime = 999999;
        int runwayIndexToFree = -1;
        int busyRunwaysCount = 0;

        for(int i=1; i<=noOfRunways; i++) {
            if(runways[i] == 0) { // If busy
                busyRunwaysCount++;
                if(runwayFinishTimes[i] < minRunwayFinishTime){
                    minRunwayFinishTime = runwayFinishTimes[i];
                    runwayIndexToFree = i;
                }
            }
        }

        int nextArrivalTime = IsEmptyList(flightList) ? 999999 : HeadOfList(flightList)->readyTime;

        // If all runways are free and queue is empty then  jump to next arrival
        if (busyRunwaysCount == 0 && IsEmptyQueue(pq) && !IsEmptyList(flightList)) {
            time = nextArrivalTime;
        }
        // If a runway is free before the next flight arrives
        else if (busyRunwaysCount > 0 && minRunwayFinishTime <= nextArrivalTime) {
            time = minRunwayFinishTime;
            runways[runwayIndexToFree] = 1;
            runwayFinishTimes[runwayIndexToFree] = 0;

            busyRunwaysCount--;
        }
        // If a flight arrives before any runway is free
        else {
            time = nextArrivalTime;
        }

        //Process Arrivals
        while(!IsEmptyList(flightList) && HeadOfList(flightList)->readyTime <= time){
            Flight *flight = DeleteFirstNode(flightList);
            newFlight(flight, pq);
        }


        int freeRunwayCount = noOfRunways - busyRunwaysCount;

        while (!IsEmptyQueue(pq) && freeRunwayCount > 0) {

            int runwayNumber = randomRunway(noOfRunways, runways);

            Flight *f = Dequeue(pq);

            f->serviceStartTime = time;
            serveFlight(f,runways, runwayNumber);
            freeRunwayCount--;
            runwayFinishTimes[runwayNumber] = time + f->serviceTime;

            //Save flight to result list
            InsertToListEnd(resultList, f);
        }

    }

    DisplayList(resultList);

    //Because assignment wants original list have the flights
    deleteList(flightList);
    flightList = resultList; // just pointing to resultList

    reportStatistics(resultList, noOfRunways, noOfFlights, time);

    exitFromTheSimulation(resultList, pq, runways);
    free(runwayFinishTimes);
    return 0;
}

void parseInput(char *programArguments[], int *noOfFlights, int *noOfRunways, int *maxReadyTime, int *maxServiceTime){
    //To be completed
    *noOfFlights = atoi(programArguments[1]);
    *noOfRunways = atoi(programArguments[2]);
    *maxReadyTime = atoi(programArguments[3]);
    *maxServiceTime = atoi(programArguments[4]);
}

List createFlightList(int numberOfFlights, int maxReadyTime, int maxServiceTime){
    //To be completed
    List flights = CreateList();
    for(int i = 0; i < numberOfFlights; i++) {
        InsertListOrderedByReadyTime(flights, createRandomFlight(maxReadyTime, maxServiceTime));
    }
    return flights;
}

int* initialiseSimulator(Queue* flightQueue, int noOfRunways){
    //To be completed
    *flightQueue = CreateQueue();


    // 0th element is extra to have 1th index is 1th runway and so on
    int *runways = malloc((noOfRunways + 1) * sizeof(int));
    //initialize all runways to 1
    for (int i = 0; i < noOfRunways + 1; i++) {
        runways[i] = 1;
    }

    return runways;
}

void newFlight(Flight* flightData,Queue flightQueue){
    //To be completed
    Enqueue(flightData, flightQueue);
}

// int *runways is the runway array
void serveFlight(Flight* flightData, int* runways, int runwayNumber){
    //To be completed
    runways[runwayNumber] = 0;
    flightData->runwayNumber = runwayNumber;
}

void reportStatistics(List flightsDataList, int noOfRunways, int numberOfFlights, int clockTime){
    //To be completed
    if (numberOfFlights == 0) {
        printf("No flights served\n");
        return;
    }

    printf("The number of runways: %d\n", noOfRunways);
    printf("The number of flights: %d\n", numberOfFlights);

    int *runwayCounts = malloc((noOfRunways + 1) * sizeof(int));
    for (int i = 1; i < noOfRunways + 1; i++) {
        runwayCounts[i] = 0;
    }
    
    int emergency_count = 0, international_count = 0, domestic_count = 0;

    int sumOfTimeSpentInQueue = 0;
    int maxWaitTime = 0;
    char airlinesArray[numberOfFlights][5];
    char destsArray[numberOfFlights][5];
    int f = 0;
    for (struct ListNode *tmp = flightsDataList->head->next; tmp != NULL; tmp = tmp->next) {
        switch (tmp->flightInformation->flightType) {
            case 'E':
                emergency_count++;
                break;
            case 'I':
                international_count++;
                break;
            case 'D':
                domestic_count++;
                break;
        }

        runwayCounts[tmp->flightInformation->runwayNumber] += 1;
        int waitTime = tmp->flightInformation->serviceStartTime - tmp->flightInformation->readyTime;
        sumOfTimeSpentInQueue += waitTime;
        if (waitTime > maxWaitTime) {
            maxWaitTime = waitTime;
        }

        strcpy(airlinesArray[f], tmp->flightInformation->airline);
        strcpy(destsArray[f], tmp->flightInformation->destination);

        f++;
    }

    int airlineMaxCount = 0;
    char *airlineMax = airlinesArray[0];
    int destMaxCount = 0;
    char *destinationMax = destsArray[0];

    //Finding most used airline and destination
    for (int i = 0; i < numberOfFlights; i++) {
        int current_airline_count = 0;
        int current_destination_count = 0;

        for (int j = 0; j < numberOfFlights; j++) {
            if (strcmp(airlinesArray[i], airlinesArray[j]) == 0) {
                current_airline_count++;
            }
            if (strcmp(destsArray[i], destsArray[j]) == 0) {
                current_destination_count++;
            }

        }

        if (current_destination_count > destMaxCount) {
            destMaxCount = current_destination_count;
            destinationMax = destsArray[i];
        }
        if (current_airline_count > airlineMaxCount) {
            airlineMaxCount = current_airline_count;
            airlineMax = airlinesArray[i];
        }

    }

    printf("Number of flights for each flight type:\n");
    printf("\tEmergency: %d\n", emergency_count);
    printf("\tInternational: %d\n", international_count);
    printf("\tDomestic: %d\n", domestic_count);

    //runways print
    printf("Number of flights for each runway: \n");
    for (int r = 1; r < noOfRunways + 1; r++) {
        printf("\tRunway %d: %d\n",r, runwayCounts[r]);
    }


    float avgTimeInQueue = (float)sumOfTimeSpentInQueue / (float)numberOfFlights;

    printf("Completion Time: %d\n", clockTime);
    printf("Average time spent in Queue: %f\n",avgTimeInQueue);
    printf("Maximum Waiting Time: %d\n", maxWaitTime);
    printf("Popular Airline: %s\n",airlineMax);
    printf("Popular Destination: %s\n",destinationMax);
    free(runwayCounts);
}

void exitFromTheSimulation(List flightList, Queue flightQueue, int *flightData){
    //To be completed
    deleteList(flightList);
    deleteQueue(flightQueue);
    free(flightData);
}


int anyFreeRunway(int numberOfRunways, int *runways) {
    for (int i = 1; i < numberOfRunways + 1; i++) {
        if (runways[i] == 1) {
            return 1;
        }
    }
    return 0;
}

int randomRunway(int numberOfRunways, int *runways) {
    int i;
    do {
        i =  rand() % numberOfRunways + 1;
    } while (runways[i] == 0);
    return i;
}
