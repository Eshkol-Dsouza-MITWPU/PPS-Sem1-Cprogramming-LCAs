#include <stdio.h>
#include <string.h>

struct Device {
    int id;
    char type[10];
    float vf;
    float ir;
    float vr;

    union ParamCheck {
        float vf;
        float ir;
        float vr;
    } check;

    char status[6];
};

int main() {
    int n, i, failCount = 0;
    float max_vf, max_ir, min_vr;
    int isFail;

    printf("Enter the number of semiconductor devices: ");
    scanf("%d", &n);

    struct Device d[n];

    for (i = 0; i < n; i++) {
        printf("\nEnter details for Device %d:\n", i + 1);
        printf("Device ID: ");
        scanf("%d", &d[i].id);
        printf("Device Type (Diode/BJT/MOSFET/LED): ");
        scanf("%s", d[i].type);
        printf("Forward Voltage Vf (V): ");
        scanf("%f", &d[i].vf);
        printf("Reverse Leakage Current Ir (uA): ");
        scanf("%f", &d[i].ir);
        printf("Rated Voltage Vr (V): ");
        scanf("%f", &d[i].vr);

        if (strcasecmp(d[i].type, "Diode") == 0) {
            max_vf = 0.8; max_ir = 5.0; min_vr = 50.0;
        } else if (strcasecmp(d[i].type, "BJT") == 0) {
            max_vf = 0.9; max_ir = 10.0; min_vr = 40.0;
        } else if (strcasecmp(d[i].type, "MOSFET") == 0) {
            max_vf = 4.0; max_ir = 1.0; min_vr = 60.0;
        } else if (strcasecmp(d[i].type, "LED") == 0) {
            max_vf = 3.6; max_ir = 10.0; min_vr = 5.0;
        } else {
            max_vf = 0.0; max_ir = 0.0; min_vr = 9999.0;
        }

        isFail = 0;

        d[i].check.vf = d[i].vf;
        if (d[i].check.vf > max_vf) {
            isFail = 1;
        }

        d[i].check.ir = d[i].ir;
        if (d[i].check.ir > max_ir) {
            isFail = 1;
        }

        d[i].check.vr = d[i].vr;
        if (d[i].check.vr < min_vr) {
            isFail = 1;
        }

        if (isFail) {
            strcpy(d[i].status, "Fail");
            failCount++;
        } else {
            strcpy(d[i].status, "Pass");
        }
    }

    printf("\n--------------------------------------------------------------------------\n");
    printf("%-10s %-10s %-10s %-12s %-10s %-10s\n", "Dev ID", "Type", "Vf (V)", "Ir (uA)", "Vr (V)", "Status");
    printf("--------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-10d %-10s %-10.2f %-12.2f %-10.2f %-10s\n",
               d[i].id, d[i].type, d[i].vf, d[i].ir, d[i].vr, d[i].status);
    }
    printf("--------------------------------------------------------------------------\n");

    printf("\nOut of Specification (Failed) Devices:\n");
    if (failCount == 0) {
        printf("None. All devices are within operating limits.\n");
    } else {
        for (i = 0; i < n; i++) {
            if (strcmp(d[i].status, "Fail") == 0) {
                printf("- Device ID: %d (%s)\n", d[i].id, d[i].type);
            }
        }
    }
    printf("Total Failed Devices: %d\n", failCount);

    return 0;
}
