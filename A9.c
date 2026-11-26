#include <stdio.h>

typedef struct {
    int id;
    float moisture;
    float temperature;
    float humidity;
    int cropHealth;
    float latitude;
    float longitude;
} FieldData;

int main() {
    FILE *fpIn, *fpOut;
    FieldData f;
    int n;

    // Step 1: Collect robot readings and store in field_data.txt
    fpOut = fopen("field_data.txt", "w");
    if (fpOut == NULL) {
        printf("Error opening field_data.txt!\n");
        return 1;
    }

    printf("Enter number of field plots: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Plot %d:\n", i + 1);
        printf("Plot ID: ");
        scanf("%d", &f.id);
        printf("Soil Moisture (%%): ");
        scanf("%f", &f.moisture);
        printf("Temperature (C): ");
        scanf("%f", &f.temperature);
        printf("Humidity (%%): ");
        scanf("%f", &f.humidity);
        printf("Crop Health Score (1-100): ");
        scanf("%d", &f.cropHealth);
        printf("GPS Latitude & Longitude: ");
        scanf("%f %f", &f.latitude, &f.longitude);

        fprintf(fpOut, "%d %.2f %.2f %.2f %d %.4f %.4f\n",
                f.id, f.moisture, f.temperature, f.humidity,
                f.cropHealth, f.latitude, f.longitude);
    }
    fclose(fpOut);

    // Step 2: Read stored data and generate field-monitoring report
    fpIn = fopen("field_data.txt", "r");
    fpOut = fopen("field_report.txt", "w");
    if (fpIn == NULL || fpOut == NULL) {
        printf("Error opening files for report generation!\n");
        return 1;
    }

    fprintf(fpOut, "================ AGRICULTURAL FIELD-MONITORING REPORT ================\n");
    fprintf(fpOut, "%-6s %-10s %-8s %-10s %-8s %-18s %-20s\n",
            "ID", "Moisture", "Temp", "Humidity", "Health", "GPS (Lat, Lon)", "Action Status");
    fprintf(fpOut, "------------------------------------------------------------------------\n");

    while (fscanf(fpIn, "%d %f %f %f %d %f %f",
                  &f.id, &f.moisture, &f.temperature, &f.humidity,
                  &f.cropHealth, &f.latitude, &f.longitude) != EOF) {
        const char *status = (f.moisture < 30.0) ? "Irrigation Required" : "Optimal";

        fprintf(fpOut, "%-6d %-9.1f%% %-7.1fC %-9.1f%% %-8d (%.2f, %.2f)   %-20s\n",
                f.id, f.moisture, f.temperature, f.humidity,
                f.cropHealth, f.latitude, f.longitude, status);
    }

    fclose(fpIn);
    fclose(fpOut);

    printf("\nData saved to 'field_data.txt' and report generated in 'field_report.txt'.\n");
    return 0;
}
