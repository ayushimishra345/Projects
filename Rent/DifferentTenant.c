#include <stdio.h>
#include <stdlib.h>
struct RentDetails {
    char date[20];
    char name[100];
    float rentAmount;
    int elecPrev, elecCurr, elecUnits;
    float elecRate, elecCost;
    int waterPrev, waterCurr, waterUnits;
    float waterRate, waterCost;
    int jeenaPrev, jeenaCurr, jeenaUnits;
    float jeenaRate, jeenaCost;
    float grandTotal;
};
void saveToFile(struct RentDetails data) {
    FILE *file;
    file = fopen("rent_records_full.txt", "a");
    if (file == NULL) {
        printf("\nError opening file!\n");
        return;
    }
    fprintf(file, "========================================================\n");
    fprintf(file, "DATE: %s  |  TENANT: %s\n", data.date, data.name);
    fprintf(file, "--------------------------------------------------------\n");
    fprintf(file, "Base Rent: Rs. %.2f\n", data.rentAmount);
    fprintf(file, "--------------------------------------------------------\n");
    fprintf(file, "%-12s %-8s %-8s %-8s %-10s\n", "UTILITY", "PREV", "CURR", "UNITS", "COST");
    fprintf(file, "--------------------------------------------------------\n");
    fprintf(file, "%-12s %-8d %-8d %-8d Rs. %.2f\n", "Electricity", data.elecPrev, data.elecCurr, data.elecUnits, data.elecCost);
    fprintf(file, "%-12s %-8d %-8d %-8d Rs. %.2f\n", "Water", data.waterPrev, data.waterCurr, data.waterUnits, data.waterCost);
    fprintf(file, "%-12s %-8d %-8d %-8d Rs. %.2f\n", "Jeena", data.jeenaPrev, data.jeenaCurr, data.jeenaUnits, data.jeenaCost);
    fprintf(file, "--------------------------------------------------------\n");
    fprintf(file, "GRAND TOTAL: Rs. %.2f\n", data.grandTotal);
    fprintf(file, "========================================================\n\n");
    fclose(file);
    printf("\n[Success] Details saved to 'rent_records_full.txt'.\n");
}
int main() {
    struct RentDetails t;
    printf("=== RENT & UTILITY BILL GENERATOR ===\n\n");
    printf("Enter Date (e.g., 15/12/2025): ");
    scanf("%s", t.date);
    printf("Enter Tenant Name: ");
    scanf(" %[^\n]s", t.name);
    printf("Enter Base House Rent: ");
    scanf("%f", &t.rentAmount);
    printf("\n--- ELECTRICITY ---\n");
    printf("Prev Reading: "); scanf("%d", &t.elecPrev);
    printf("Curr Reading: "); scanf("%d", &t.elecCurr);
    printf("Rate per Unit: "); scanf("%f", &t.elecRate);
    t.elecUnits = t.elecCurr - t.elecPrev;
    t.elecCost = t.elecUnits * t.elecRate;
    printf("\n--- WATER ---\n");
    printf("Prev Reading: "); scanf("%d", &t.waterPrev);
    printf("Curr Reading: "); scanf("%d", &t.waterCurr);
    printf("Rate per Unit: "); scanf("%f", &t.waterRate);
    t.waterUnits = t.waterCurr - t.waterPrev;
    t.waterCost = t.waterUnits * t.waterRate;
    printf("\n--- JEENA (STAIRCASE) ---\n");
    printf("Prev Reading: "); scanf("%d", &t.jeenaPrev);
    printf("Curr Reading: "); scanf("%d", &t.jeenaCurr);
    printf("Rate per Unit: "); scanf("%f", &t.jeenaRate);
    t.jeenaUnits = t.jeenaCurr - t.jeenaPrev;
    t.jeenaCost = t.jeenaUnits * t.jeenaRate;
    t.grandTotal = t.rentAmount + t.elecCost + t.waterCost + t.jeenaCost;
    printf("\n\n");
    printf("========================================================\n");
    printf("                 OFFICIAL RENT RECEIPT                  \n");
    printf("========================================================\n");
    printf(" Date: %s\n", t.date);
    printf(" Name: %s\n", t.name);
    printf("--------------------------------------------------------\n");
    printf(" %-12s %-8s %-8s %-8s %-10s\n", "UTILITY", "PREV", "CURR", "UNITS", "COST");
    printf("--------------------------------------------------------\n");
    printf(" %-12s %-8d %-8d %-8d Rs. %.2f\n", "Electricity", t.elecPrev, t.elecCurr, t.elecUnits, t.elecCost);
    printf(" %-12s %-8d %-8d %-8d Rs. %.2f\n", "Water", t.waterPrev, t.waterCurr, t.waterUnits, t.waterCost);
    printf(" %-12s %-8d %-8d %-8d Rs. %.2f\n", "Jeena", t.jeenaPrev, t.jeenaCurr, t.jeenaUnits, t.jeenaCost);
    printf("--------------------------------------------------------\n");
    printf(" BASE RENT:                                  Rs. %.2f\n", t.rentAmount);
    printf(" TOTAL PAYABLE:                              Rs. %.2f\n", t.grandTotal);
    printf("========================================================\n");
    saveToFile(t);
    return 0;
}
