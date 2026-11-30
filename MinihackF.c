#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX_SLOTS 15
#define VEHICLE_LENGTH 20
#define TYPE_LENGTH 10


struct ParkingSlot
{
    int slotNumber;
    char vehicleNumber[VEHICLE_LENGTH];
    char vehicleType[TYPE_LENGTH];
    int isOccupied;
};

struct ParkingSlot parking[MAX_SLOTS];


void readLine(const char *prompt, char *buffer, int size)
{
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
    {
        printf("\nInput ended.\n");
        exit(0);
    }

    if (strchr(buffer, '\n') == NULL)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    }
    else
    {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}


int readInt(const char *prompt)
{
    char input[100];
    char *end;
    long value;

    while (1)
    {
        readLine(prompt, input, sizeof(input));

        errno = 0;
        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
        {
            end++;
        }

        if (end != input && *end == '\0' &&
            errno != ERANGE &&
            value >= INT_MIN && value <= INT_MAX)
        {
            return (int)value;
        }

        printf("Invalid input! Enter a valid integer.\n");
    }
}


int getParkingRate(const char type[])
{
    if (strcmp(type, "BIKE") == 0)
    {
        return 10;
    }
    else if (strcmp(type, "CAR") == 0)
    {
        return 20;
    }
    else if (strcmp(type, "TRUCK") == 0)
    {
        return 40;
    }

    return 0;
}


int isValidRegistration(const char vehicle[])
{
    int i;
    int digitCount = 0;
    int length = (int)strlen(vehicle);

    
    if (length < 9 || length > 10)
    {
        return 0;
    }

    
    if (!isalpha((unsigned char)vehicle[0]) ||
        !isalpha((unsigned char)vehicle[1]))
    {
        return 0;
    }

    
    if (!isdigit((unsigned char)vehicle[2]) ||
        !isdigit((unsigned char)vehicle[3]))
    {
        return 0;
    }

    
    i = 4;

    if (!isalpha((unsigned char)vehicle[i]))
    {
        return 0;
    }

    i++;

    if (isalpha((unsigned char)vehicle[i]))
    {
        i++;
    }

    
    while (vehicle[i] != '\0')
    {
        if (!isdigit((unsigned char)vehicle[i]))
        {
            return 0;
        }

        digitCount++;
        i++;
    }

    return digitCount >= 1 && digitCount <= 4;
}


void initializeParking()
{
    int i;

    for (i = 0; i < MAX_SLOTS; i++)
    {
        parking[i].slotNumber = i + 1;
        parking[i].vehicleNumber[0] = '\0';
        parking[i].vehicleType[0] = '\0';
        parking[i].isOccupied = 0;
    }
}


int findVehicle(const char vehicle[])
{
    int i;

    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].isOccupied &&
            strcmp(parking[i].vehicleNumber, vehicle) == 0)
        {
            return i;
        }
    }

    return -1;
}


int findFreeSlot()
{
    int i;

    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (!parking[i].isOccupied)
        {
            return i;
        }
    }

    return -1;
}


void vehicleEntry()
{
    char vehicle[100];
    char type[100];
    int index;
    int i;

    readLine("Enter vehicle registration number: ",
             vehicle, sizeof(vehicle));

    
    char *start = vehicle;

    while (isspace((unsigned char)*start))
    {
        start++;
    }

    memmove(vehicle, start, strlen(start) + 1);

    int length = (int)strlen(vehicle);

    while (length > 0 &&
           isspace((unsigned char)vehicle[length - 1]))
    {
        vehicle[--length] = '\0';
    }

    if (length == 0 || length >= VEHICLE_LENGTH)
    {
        printf("Invalid registration number!\n");
        return;
    }

    
    for (i = 0; vehicle[i] != '\0'; i++)
    {
        vehicle[i] = (char)toupper((unsigned char)vehicle[i]);
    }

    
    if (!isValidRegistration(vehicle))
    {
        printf("Invalid vehicle registration number!\n");
        printf("Example: UP16AB1234\n");
        return;
    }

    
    if (findVehicle(vehicle) != -1)
    {
        printf("This vehicle is already parked!\n");
        return;
    }

    
    while (1)
    {
        readLine("Enter vehicle type (Car/Bike/Truck): ",
                 type, sizeof(type));

        
        for (i = 0; type[i] != '\0'; i++)
        {
            type[i] = (char)toupper((unsigned char)type[i]);
        }

        if (strcmp(type, "CAR") == 0 ||
            strcmp(type, "BIKE") == 0 ||
            strcmp(type, "TRUCK") == 0)
        {
            break;
        }

        printf("Invalid vehicle type! Enter Car, Bike or Truck.\n");
    }


    index = findFreeSlot();

    if (index == -1)
    {
        printf("\nPARKING FULL!\n");
        return;
    }

    
    strcpy(parking[index].vehicleNumber, vehicle);
    strcpy(parking[index].vehicleType, type);
    parking[index].isOccupied = 1;

    printf("\nVehicle successfully registered!\n");
    printf("Vehicle Type: %s\n", type);
    printf("Assigned Slot: %d\n",
           parking[index].slotNumber);
    printf("Parking Rate: Rs. %d/hour\n",
           getParkingRate(type));
}


void vehicleExit()
{
    char vehicle[100];
    int index;
    int minutes;
    int rate;
    double fee;
    int i;

    readLine("Enter vehicle registration number: ",
             vehicle, sizeof(vehicle));

    
    for (i = 0; vehicle[i] != '\0'; i++)
    {
        vehicle[i] = (char)toupper((unsigned char)vehicle[i]);
    }

    index = findVehicle(vehicle);

    if (index == -1)
    {
        printf("Vehicle not found!\n");
        return;
    }

    minutes = readInt("Enter parking duration in minutes: ");

    if (minutes <= 0)
    {
        printf("Duration must be greater than zero!\n");
        return;
    }

    
    rate = getParkingRate(parking[index].vehicleType);

    if (rate == 0)
    {
        printf("Unable to calculate parking fee!\n");
        return;
    }

    
    fee = ((double)minutes * rate) / 60.0;

    printf("\n========== PARKING BILL ==========\n");
    printf("Vehicle Number : %s\n",
           parking[index].vehicleNumber);
    printf("Vehicle Type   : %s\n",
           parking[index].vehicleType);
    printf("Parking Slot   : %d\n",
           parking[index].slotNumber);
    printf("Duration       : %d minutes\n", minutes);
    printf("Rate           : Rs. %d/hour\n", rate);
    printf("Billing Method : Exact Time Billing\n");
    printf("Total Fee      : Rs. %.2f\n", fee);
    printf("==================================\n");

    
    parking[index].isOccupied = 0;
    parking[index].vehicleNumber[0] = '\0';
    parking[index].vehicleType[0] = '\0';

    printf("Vehicle exited successfully!\n");
    printf("Parking slot is now available.\n");
}


void displayStatus()
{
    int i;
    int occupied = 0;
    int available = 0;

    printf("\n========== PARKING STATUS ==========\n");

    for (i = 0; i < MAX_SLOTS; i++)
    {
        printf("Slot %02d : ", parking[i].slotNumber);

        if (parking[i].isOccupied)
        {
            printf("OCCUPIED - %s (%s)\n",
                   parking[i].vehicleNumber,
                   parking[i].vehicleType);
            occupied++;
        }
        else
        {
            printf("AVAILABLE\n");
            available++;
        }
    }

    printf("------------------------------------\n");
    printf("Total Slots     : %d\n", MAX_SLOTS);
    printf("Occupied Slots  : %d\n", occupied);
    printf("Available Slots : %d\n", available);
    printf("====================================\n");
}


void searchVehicle()
{
    char vehicle[100];
    int index;
    int i;

    readLine("Enter vehicle registration number: ",
             vehicle, sizeof(vehicle));

    for (i = 0; vehicle[i] != '\0'; i++)
    {
        vehicle[i] = (char)toupper((unsigned char)vehicle[i]);
    }

    index = findVehicle(vehicle);

    if (index == -1)
    {
        printf("Vehicle not found in parking!\n");
    }
    else
    {
        printf("\nVehicle Found!\n");
        printf("Registration Number: %s\n",
               parking[index].vehicleNumber);
        printf("Vehicle Type: %s\n",
               parking[index].vehicleType);
        printf("Parking Slot: %d\n",
               parking[index].slotNumber);
        printf("Parking Rate: Rs. %d/hour\n",
               getParkingRate(parking[index].vehicleType));
    }
}


void displayVehicles()
{
    int i;
    int count = 0;

    printf("\n====== PARKED VEHICLES ======\n");

    for (i = 0; i < MAX_SLOTS; i++)
    {
        if (parking[i].isOccupied)
        {
            printf("Slot %d : %s (%s)\n",
                   parking[i].slotNumber,
                   parking[i].vehicleNumber,
                   parking[i].vehicleType);
            count++;
        }
    }

    if (count == 0)
    {
        printf("No vehicles currently parked.\n");
    }

    printf("Total Parked Vehicles: %d\n", count);
    printf("=============================\n");
}


int main()
{
    int choice;

    initializeParking();

    printf("\n");
    printf("====================================\n");
    printf("    SMART CAMPUS PARKING SYSTEM\n");
    printf("====================================\n");

    printf("\nParking Rates:\n");
    printf("Bike  : Rs. 10/hour\n");
    printf("Car   : Rs. 20/hour\n");
    printf("Truck : Rs. 40/hour\n");

    printf("\nBilling Method: Exact Time Billing\n");

    while (1)
    {
        printf("\n----------- MAIN MENU -----------\n");
        printf("1. Vehicle Entry\n");
        printf("2. Vehicle Exit\n");
        printf("3. Display Parking Status\n");
        printf("4. Search Vehicle\n");
        printf("5. Display Parked Vehicles\n");
        printf("6. Exit Program\n");
        printf("---------------------------------\n");

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1:
                vehicleEntry();
                break;

            case 2:
                vehicleExit();
                break;

            case 3:
                displayStatus();
                break;

            case 4:
                searchVehicle();
                break;

            case 5:
                displayVehicles();
                break;

            case 6:
                printf("Thank you for using Smart Parking!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}