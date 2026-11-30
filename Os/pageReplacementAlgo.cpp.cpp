
#include <stdio.h>

void FIFO(int ref[], int n, int frames) {
    int frame[frames], faults = 0, pointer = 0;

    for (int i = 0; i < frames; i++)
        frame[i] = -1;

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < frames; j++) {
            if (frame[j] == ref[i]) {
                found = 1;
                break;
            }
        }

        if (found == 0) {
            frame[pointer] = ref[i];
            pointer = (pointer + 1) % frames; 
            faults++;
            printf("%d : Fault\t", ref[i]);
        } else {
            printf("%d : Hit\t", ref[i]);
        }

        for (int j = 0; j < frames; j++)
            printf("%d ", frame[j]);

        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

void LRU(int ref[], int n, int frames) {
    int frame[frames], lastUsed[frames];
    int faults = 0, time = 0;

    for (int i = 0; i < frames; i++) {
        frame[i] = -1;
        lastUsed[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        int found = 0, pos = -1;

        for (int j = 0; j < frames; j++) {
            if (frame[j] == ref[i]) {
                found = 1;
                pos = j;
                break;
            }
        }

        if (found == 1) {
            lastUsed[pos] = time++;
            printf("%d : Hit\t", ref[i]);
        } else {
            int replace = -1;

            for (int j = 0; j < frames; j++) {
                if (frame[j] == -1) {
                    replace = j;
                    break;
                }
            }

            if (replace == -1) {
                replace = 0;

                for (int j = 1; j < frames; j++) {
                    if (lastUsed[j] < lastUsed[replace])
                        replace = j;
                }
            }

            frame[replace] = ref[i];
            lastUsed[replace] = time++;
            faults++;

            printf("%d : Fault\t", ref[i]);
        }

        for (int j = 0; j < frames; j++)
            printf("%d ", frame[j]);

        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

void Optimal(int ref[], int n, int frames) {
    int frame[frames], faults = 0;

    for (int i = 0; i < frames; i++)
        frame[i] = -1;

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < frames; j++) {
            if (frame[j] == ref[i]) {
                found = 1;
                break;
            }
        }

        if (found == 0) {
            int replace = -1;

            for (int j = 0; j < frames; j++) {
                if (frame[j] == -1) {
                    replace = j;
                    break;
                }
            }

			if (replace == -1) {
			    int farthest = -1;
			
			    for (int j = 0; j < frames; j++) {
			        int k = i + 1;
			
			        while (k < n && ref[k] != frame[j])
			            k++;
			
			        if (k > farthest) {
			            farthest = k;
			            replace = j;
			        }
			    }
			}

            frame[replace] = ref[i];
            faults++;

            printf("%d : Fault\t", ref[i]);
        } else {
            printf("%d : Hit\t", ref[i]);
        }

        for (int j = 0; j < frames; j++)
            printf("%d ", frame[j]);

        printf("\n");
    }

    printf("Total Page Faults = %d\n", faults);
}

int main() {
    int NoOfFrames, sizeOfRefString;

    printf("Enter no of frames: ");
    scanf("%d", &NoOfFrames);

    if (NoOfFrames <= 0) {
        printf("Invalid number of frames\n");
        return 1;
    }

    printf("Enter size of ref string: ");
    scanf("%d", &sizeOfRefString);

    if (sizeOfRefString <= 0) {
        printf("Invalid reference string size\n");
        return 1;
    }

    int RefString[sizeOfRefString];

    printf("Enter ref string: ");
    for (int i = 0; i < sizeOfRefString; i++)
        scanf("%d", &RefString[i]);

    int choice;

    do {
        printf("\n\n1. FIFO");
        printf("\n2. LRU");
        printf("\n3. Optimal");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nFIFO Page Replacement\n");
                FIFO(RefString, sizeOfRefString, NoOfFrames);
                break;

            case 2:
                printf("\nLRU Page Replacement\n");
                LRU(RefString, sizeOfRefString, NoOfFrames);
                break;

            case 3:
                printf("\nOptimal Page Replacement\n");
                Optimal(RefString, sizeOfRefString, NoOfFrames);
                break;

            case 4:
                printf("Exiting program\n");
                break;

            default:
                printf("Invalid choice\n");
        }
    } while (choice != 4);

    return 0;
}

