//
//
//

#include "flight.h"

#include <string.h> // Check if string.h is allowed

//This function will create a dynamically allocated flight with random values and return its address.
Flight * createRandomFlight(int maxReadyTime, int maxServiceTime){
    //To be completed
    Flight *flight = malloc(sizeof(Flight));
    if (flight == NULL) {
        perror("malloc");
        return NULL;
    }

    //Asssigning random values
    char types[4] =  {'E','I', 'D'};
    int type = rand() % 3;
    flight->flightType = types[type];

    char airlines[38][5] = {"AQ", "DM", "BJ", "RL", "GB", "ZA", "VX", "JP", "ML", "VF",
        "DW", "SU", "SM", "KJ", "YE", "VJ", "QH", "HD", "UJ", "EI",
        "EG", "RV", "ZI", "KI", "QB", "LD", "UX", "NX", "HM", "CY",
        "AA", "AZ", "EK", "ED", "ZW", "YI", "GN", "ZB"
    };
    char destinations[38][5] = {"JYH", "DWI", "ABJ", "ABG", "ABX", "CYD", "AES", "ADR", "AEK", "TKJ",
        "UCR", "AFL", "AAW", "AAZ", "ACQ", "AFF", "FLA", "ADO", "LMU", "EIN",
        "EUK", "ROU", "AAF", "AAG", "AAJ", "AHK", "AEA", "AMU", "SEY", "LCA",
        "MAP", "CAI", "MCM", "AXE", "AWI", "RSI", "AGN", "ABN"
    };

    int airline_index = rand() % 38;
    int destination_index = rand() % 38;

    strcpy(flight->airline, airlines[airline_index]);
    strcpy(flight->destination, destinations[destination_index]);

    flight->serviceStartTime = 0;
    flight->serviceTime = rand() % maxServiceTime + 1;

    flight->readyTime = rand() % maxReadyTime + 1;
    flight->runwayNumber = 0;

    return flight;
}

//This function gets a flights address and prints its values.
void printFlightInformation(Flight* flight){
    if(flight != NULL){
        printf("%c %2d %2d %2d %2d %3s %4s\n", flight->flightType, flight->readyTime, flight->serviceTime, flight->serviceStartTime, flight->runwayNumber, flight->airline, flight->destination);
    }
}
