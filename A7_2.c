#include <stdio.h>
#include <string.h>

struct Device {
    int id;
    char type[10];
    float vf;
    float ir;
    float vr;
    char status[6];
};

// Function receives a POINTER to a single Device struct
void validateDevice(struct Device *ptr) {
    float max_vf = 0.0, max_ir = 0.0, min_vr = 9999.0;

    // Notice we use '->' instead of '.' because ptr is an address!
    if (strcasecmp(ptr->type, "Diode") == 0) {
        max_vf = 0.8; max_ir = 5.0; min_vr = 50.0;
    } else if (strcasecmp(ptr->type, "BJT") == 0) {
        max_vf = 0.9; max_ir = 10.0; min_vr = 40.0;
    } else if (strcasecmp(ptr->type, "MOSFET") == 0) {
        max_vf = 4.0; max_ir = 1.0; min_vr = 60.0;
    } else if (strcasecmp(ptr->type, "LED") == 0) {
        max_vf = 3.6; max_ir = 10.0; min_vr = 5.0;
    }

    if (ptr->vf > max_vf || ptr->ir > max_ir || ptr->vr < min_vr) {
        strcpy(ptr->status, "Fail"); // Directly updates the original struct in main()!
    } else {
        strcpy(ptr->status, "Pass");
    }
}

int main() {
    int n, i;
    printf("Enter number of devices: ");
    scanf("%d", &n);

    struct Device d[n];

    for (i = 0; i < n; i++) {
        printf("\nDevice %d (ID Type Vf Ir Vr): ", i + 1);
        scanf("%d %s %f %f %f", &d[i].id, d[i].type, &d[i].vf, &d[i].ir, &d[i].vr);

        // Pass the memory address (&d[i]) of the current struct to the function
        validateDevice(&d[i]);
    }

    printf("\nID\tType\tStatus\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%s\t%s\n", d[i].id, d[i].type, d[i].status);
    }

    return 0;
}
