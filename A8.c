#include <stdio.h>
#include <string.h>

struct Sensor {
    int id;
    char type[20];
    float reading;
    float min;
    float max;
    char status[10];
};

void inputSensors(struct Sensor *s, int n) {
    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Sensor %d:\n", i + 1);
        printf("Sensor ID: ");
        scanf("%d", &(s + i)->id);
        printf("Sensor Type: ");
        scanf("%s", (s + i)->type);
        printf("Measured Reading: ");
        scanf("%f", &(s + i)->reading);
        printf("Minimum Value: ");
        scanf("%f", &(s + i)->min);
        printf("Maximum Value: ");
        scanf("%f", &(s + i)->max);
    }
}

void checkStatus(struct Sensor *s, int n) {
    for (int i = 0; i < n; i++) {
        if ((s + i)->reading >= (s + i)->min && (s + i)->reading <= (s + i)->max)
            strcpy((s + i)->status, "Normal");
        else
            strcpy((s + i)->status, "Abnormal");
    }
}

void displaySensors(struct Sensor *s, int n) {
    printf("\n--- Sensor Report ---\n");
    printf("ID\tType\t\tReading\tRange\t\tStatus\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%s\t\t%.2f\t%.2f - %.2f\t%s\n",
               (s + i)->id, (s + i)->type, (s + i)->reading,
               (s + i)->min, (s + i)->max, (s + i)->status);
    }
}

float averageReading(struct Sensor *s, int n, char t[]) {
    float sum = 0;
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp((s + i)->type, t) == 0) {
            sum += (s + i)->reading;
            count++;
        }
    }
    return (count == 0) ? 0 : (sum / count);
}

void displayAbnormal(struct Sensor *s, int n) {
    printf("\nAbnormal Sensors:\n");
    int flag = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp((s + i)->status, "Abnormal") == 0) {
            printf("ID: %d | Type: %s | Reading: %.2f\n",
                   (s + i)->id, (s + i)->type, (s + i)->reading);
            flag = 1;
        }
    }
    if (!flag) printf("None\n");
}

int main() {
    int n;
    char type[20];

    printf("Enter number of sensors: ");
    scanf("%d", &n);

    struct Sensor s[n];

    inputSensors(s, n);
    checkStatus(s, n);
    displaySensors(s, n);

    printf("\nEnter sensor type to find average: ");
    scanf("%s", type);
    printf("Average %s Reading: %.2f\n", type, averageReading(s, n, type));

    displayAbnormal(s, n);

    return 0;
}
