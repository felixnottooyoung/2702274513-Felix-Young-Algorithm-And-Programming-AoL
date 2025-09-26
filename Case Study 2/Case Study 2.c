#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//Display menu
void choiceMenu(){
    printf("What do you want to do?\n");
    printf("1. Display data\n");
    printf("2. Search Data\n");
    printf("3. Sort Data\n");
    printf("4. Export data\n");
    printf("5. Exit\n");
    printf("Your choice: ");
}
//Footer 1

//Struct of datas
struct Data{
    char location[101];
    char city[101];
    long long int price;
    long long int rooms;
    long long int bathroom;
    long long int carpark;
    char type[101];
    char furnish[101];
}entry[9999999];
//Footer 2

//Read from a file
int readFile(struct Data entry[], int dataCount){
    FILE *file = fopen("file.csv", "r");

    if(file == NULL){
        return -1;
    }

    fscanf(file, "Location 1,Location 2,Price,Rooms,Bathrooms,CarParks,Type,Furnish\n");

    while(fscanf(file, "%[^,],%[^,],%lld,%lld,%lld,%lld,%[^,],%s\n", &entry[dataCount].location, &entry[dataCount].city, &entry[dataCount].price, &entry[dataCount].rooms, &entry[dataCount].bathroom, &entry[dataCount].carpark, &entry[dataCount].type, &entry[dataCount].furnish) == 8){
        dataCount++;
    }

    fclose(file);
    return dataCount;
}
//Footer 3

//Display data
void display(int n, int counter){
    printf("\n==================================================================================================================================================");
    printf("\n||%-31s||%-21s||%-11s||%-11s||%-11s||%-11s||%-16s||%-16s||\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
    printf("==================================================================================================================================================\n");

    for(int i=0;i<counter;i++){
        if(i == n){
            break;
        }
        printf("||%-31s||%-21s||%-11lld||%-11lld||%-11lld||%-11lld||%-16s||%-16s||\n", entry[i].location, entry[i].city, entry[i].price, entry[i].rooms, entry[i].bathroom, entry[i].carpark, entry[i].type, entry[i].furnish);
    }
    printf("==================================================================================================================================================\n");
}
//Footer 4

//Linear search for search data (str column)
void linearSearchStr(struct Data entry[], char findStr[], char column[], int counter){
    int available = 0;
    for(int i=0;i<counter;i++){
        if((strcmpi(column, "location") == 0 && strcmpi(findStr, entry[i].location) == 0) ||
           (strcmpi(column, "city") == 0 && strcmpi(findStr, entry[i].city) == 0) ||
           (strcmpi(column, "type") == 0 && strcmpi(findStr, entry[i].type) == 0) ||
           (strcmpi(column, "furnish") == 0 && strcmpi(findStr, entry[i].furnish) == 0)){
            available++;
            if(available == 1){
                printf("\nData found. Detail of data:\n");
                printf("\n==================================================================================================================================================");
                printf("\n||%-31s||%-21s||%-11s||%-11s||%-11s||%-11s||%-16s||%-16s||\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
                printf("==================================================================================================================================================\n");
            }
            printf("||%-31s||%-21s||%-11lld||%-11lld||%-11lld||%-11lld||%-16s||%-16s||\n", entry[i].location, entry[i].city, entry[i].price, entry[i].rooms, entry[i].bathroom, entry[i].carpark, entry[i].type, entry[i].furnish);
        }
        if(available >= 1 && i == counter-1){
            printf("==================================================================================================================================================\n");
        }
    }
    if(available == 0){
        printf("\nData not found.\n");
    }
}
//Footer 5

//Linear search for search data (int column)
void linearSearchInt(struct Data entry[], long long int findInt, char column[], int counter){
    int available = 0;
    for(int i=0;i<counter;i++){
        if((strcmpi(column, "price") == 0 && findInt == entry[i].price) ||
           (strcmpi(column, "rooms") == 0 && findInt == entry[i].rooms) ||
           (strcmpi(column, "bathroom") == 0 && findInt == entry[i].bathroom) ||
           (strcmpi(column, "carpark") == 0 && findInt == entry[i].carpark)){
            available++;
            if(available == 1){
                printf("\nData found. Detail of data:\n");
                printf("\n==================================================================================================================================================");
                printf("\n||%-31s||%-21s||%-11s||%-11s||%-11s||%-11s||%-16s||%-16s||\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
                printf("==================================================================================================================================================\n");
            }
            printf("||%-31s||%-21s||%-11lld||%-11lld||%-11lld||%-11lld||%-16s||%-16s||\n", entry[i].location, entry[i].city, entry[i].price, entry[i].rooms, entry[i].bathroom, entry[i].carpark, entry[i].type, entry[i].furnish);
        }
        if(available >= 1 && i == counter-1){
            printf("==================================================================================================================================================\n");
        }
    }
    if(available == 0){
        printf("\nData not found.\n");
    }
}
//Footer 6

//Sort in ascending order
long long int partitionAsc(struct Data entry[], char column[], long long int left, long long int right){
    long long int i = left-1;
    char temp[101];
    long long int tempInt;

    for(int j=left;j<=right;j++){
        if((strcmpi(column, "price") == 0 && entry[j].price < entry[right].price) ||
           (strcmpi(column, "rooms") == 0 && entry[j].rooms < entry[right].rooms) ||
           (strcmpi(column, "bathroom") == 0 && entry[j].bathroom < entry[right].bathroom) ||
           (strcmpi(column, "carpark") == 0 && entry[j].carpark < entry[right].carpark) ||
           (strcmpi(column, "location") == 0 && strcmp(entry[j].location, entry[right].location) < 0) ||
           (strcmpi(column, "city") == 0 && strcmp(entry[j].city, entry[right].city) < 0) ||
           (strcmpi(column, "type") == 0 && strcmp(entry[j].type, entry[right].type) < 0) ||
           (strcmpi(column, "furnish") == 0 && strcmp(entry[j].furnish, entry[right].furnish) < 0)){
            i++;
            tempInt = entry[i].price;
            entry[i].price = entry[j].price;
            entry[j].price = tempInt;

            tempInt = entry[i].rooms;
            entry[i].rooms = entry[j].rooms;
            entry[j].rooms = tempInt;

            tempInt = entry[i].bathroom;
            entry[i].bathroom = entry[j].bathroom;
            entry[j].bathroom = tempInt;

            tempInt = entry[i].carpark;
            entry[i].carpark = entry[j].carpark;
            entry[j].carpark = tempInt;

            strcpy(temp, entry[i].location);
            strcpy(entry[i].location, entry[j].location);
            strcpy(entry[j].location, temp);

            strcpy(temp, entry[i].city);
            strcpy(entry[i].city, entry[j].city);
            strcpy(entry[j].city, temp);

            strcpy(temp, entry[i].type);
            strcpy(entry[i].type, entry[j].type);
            strcpy(entry[j].type, temp);

            strcpy(temp, entry[i].furnish);
            strcpy(entry[i].furnish, entry[j].furnish);
            strcpy(entry[j].furnish, temp);
        }
    }

    i++;
    tempInt = entry[i].price;
    entry[i].price = entry[right].price;
    entry[right].price = tempInt;

    tempInt = entry[i].rooms;
    entry[i].rooms = entry[right].rooms;
    entry[right].rooms = tempInt;

    tempInt = entry[i].bathroom;
    entry[i].bathroom = entry[right].bathroom;
    entry[right].bathroom = tempInt;

    tempInt = entry[i].carpark;
    entry[i].carpark = entry[right].carpark;
    entry[right].carpark = tempInt;

    strcpy(temp, entry[i].location);
    strcpy(entry[i].location, entry[right].location);
    strcpy(entry[right].location, temp);

    strcpy(temp, entry[i].city);
    strcpy(entry[i].city, entry[right].city);
    strcpy(entry[right].city, temp);

    strcpy(temp, entry[i].type);
    strcpy(entry[i].type, entry[right].type);
    strcpy(entry[right].type, temp);

    strcpy(temp, entry[i].furnish);
    strcpy(entry[i].furnish, entry[right].furnish);
    strcpy(entry[right].furnish, temp);
    return i;
}

void quickSortAsc(struct Data entry[], char column[], long long int left, long long int right){
    if(left < right){
        long long int mid = partitionAsc(entry, column, left, right);

        quickSortAsc(entry, column, left, mid-1);
        quickSortAsc(entry, column, mid+1, right);
    }
}
//Footer 7


//Sort in descending order
long long int partitionDsc(struct Data entry[], char column[], long long int left, long long int right){
    long long int i = left-1;
    char temp[101];
    long long int tempInt;

    for(int j=left;j<=right;j++){
        if((strcmpi(column, "price") == 0 && entry[j].price > entry[right].price) ||
           (strcmpi(column, "rooms") == 0 && entry[j].rooms > entry[right].rooms) ||
           (strcmpi(column, "bathroom") == 0 && entry[j].bathroom > entry[right].bathroom) ||
           (strcmpi(column, "carpark") == 0 && entry[j].carpark > entry[right].carpark) ||
           (strcmpi(column, "location") == 0 && strcmp(entry[j].location, entry[right].location) > 0) ||
           (strcmpi(column, "city") == 0 && strcmp(entry[j].city, entry[right].city) > 0) ||
           (strcmpi(column, "type") == 0 && strcmp(entry[j].type, entry[right].type) > 0) ||
           (strcmpi(column, "furnish") == 0 && strcmp(entry[j].furnish, entry[right].furnish) > 0)){
            i++;
            tempInt = entry[i].price;
            entry[i].price = entry[j].price;
            entry[j].price = tempInt;

            tempInt = entry[i].rooms;
            entry[i].rooms = entry[j].rooms;
            entry[j].rooms = tempInt;

            tempInt = entry[i].bathroom;
            entry[i].bathroom = entry[j].bathroom;
            entry[j].bathroom = tempInt;

            tempInt = entry[i].carpark;
            entry[i].carpark = entry[j].carpark;
            entry[j].carpark = tempInt;

            strcpy(temp, entry[i].location);
            strcpy(entry[i].location, entry[j].location);
            strcpy(entry[j].location, temp);

            strcpy(temp, entry[i].city);
            strcpy(entry[i].city, entry[j].city);
            strcpy(entry[j].city, temp);

            strcpy(temp, entry[i].type);
            strcpy(entry[i].type, entry[j].type);
            strcpy(entry[j].type, temp);

            strcpy(temp, entry[i].furnish);
            strcpy(entry[i].furnish, entry[j].furnish);
            strcpy(entry[j].furnish, temp);
        }
    }

    i++;
    tempInt = entry[i].price;
    entry[i].price = entry[right].price;
    entry[right].price = tempInt;

    tempInt = entry[i].rooms;
    entry[i].rooms = entry[right].rooms;
    entry[right].rooms = tempInt;

    tempInt = entry[i].bathroom;
    entry[i].bathroom = entry[right].bathroom;
    entry[right].bathroom = tempInt;

    tempInt = entry[i].carpark;
    entry[i].carpark = entry[right].carpark;
    entry[right].carpark = tempInt;

    strcpy(temp, entry[i].location);
    strcpy(entry[i].location, entry[right].location);
    strcpy(entry[right].location, temp);

    strcpy(temp, entry[i].city);
    strcpy(entry[i].city, entry[right].city);
    strcpy(entry[right].city, temp);

    strcpy(temp, entry[i].type);
    strcpy(entry[i].type, entry[right].type);
    strcpy(entry[right].type, temp);

    strcpy(temp, entry[i].furnish);
    strcpy(entry[i].furnish, entry[right].furnish);
    strcpy(entry[right].furnish, temp);
    return i;
}

void quickSortDsc(struct Data entry[], char column[], long long int left, long long int right){
    if(left < right){
        long long int mid = partitionDsc(entry, column, left, right);

        quickSortDsc(entry, column, left, mid-1);
        quickSortDsc(entry, column, mid+1, right);
    }
}
//Footer 8

//Export to a file
int exportTo(struct Data entry[], char withFormat[], int counter){
    FILE *writeTo = fopen(withFormat, "w");

    if(writeTo == NULL){
        return -1;
    }

    fprintf(writeTo, "Location 1,Location 2,Price,Rooms,Bathrooms,CarParks,Type,Furnish\n");

    for(int i=0;i<counter;i++){
        fprintf(writeTo, "%s,%s,%lld,%lld,%lld,%lld,%s,%s\n", entry[i].location, entry[i].city, entry[i].price, entry[i].rooms, entry[i].bathroom, entry[i].carpark, entry[i].type, entry[i].furnish);
    }

    fclose(writeTo);
    return 0;
}
//Footer 9

int main(){
    int choice;
    int n;
    char column[101];
    char findStr[101];
    long long int findInt;
    char ascOrDsc[101];
    char fileName[101];
    char withFormat[101];
    int counter;
    int indicator;

    do{
        choiceMenu();
        scanf("%d", &choice);

        system("cls");

        switch(choice){
            //Display data
            case(1):
                counter = readFile(entry, 0);

                if(counter == -1){
                    printf("Failed to read the file.\n");
                    return 1;
                }

                do{
                    system("cls");
                    printf("Number of rows: ");
                    scanf("%d", &n);
                }while(n <= 0);

                display(n, counter);

                getchar();
                printf("\nPress ENTER to proceed.....");getchar();
                break;

            //Search data
            case(2):
                counter = readFile(entry, 0);

                if(counter == -1){
                    printf("Failed to read the file.\n");
                    return 1;
                }

                printf("Choose column: ");
                scanf("%s", &column);

                if(strcmpi(column, "location") == 0 ||
                   strcmpi(column, "city") == 0 ||
                   strcmpi(column, "type") == 0 ||
                   strcmpi(column, "furnish") == 0){
                    printf("\nWhat data do you want to find? ");
                    scanf("%s", &findStr);
                    linearSearchStr(entry, findStr, column, counter);
                }
                else if(strcmpi(column, "price") == 0 ||
                        strcmpi(column, "rooms") == 0 ||
                        strcmpi(column, "bathroom") == 0 ||
                        strcmpi(column, "carpark") == 0){
                    printf("\nWhat data do you want to find? ");
                    scanf("%lld", &findInt);
                    linearSearchInt(entry, findInt, column, counter);
                }
                else{
                    printf("\nInvalid choice.\n");
                }

                getchar();
                printf("\nPress ENTER to proceed.....");getchar();
                break;

            //Sort data
            case(3):
                counter = readFile(entry, 0);

                if(counter == -1){
                    printf("Failed to read the file.\n");
                    return 1;
                }

                printf("Choose column: ");
                scanf("%s", column);

                if(strcmpi(column, "price") == 0 ||
                   strcmpi(column, "rooms") == 0 ||
                   strcmpi(column, "bathroom") == 0 ||
                   strcmpi(column, "carpark") == 0 ||
                   strcmpi(column, "location") == 0 ||
                   strcmpi(column, "city") == 0 ||
                   strcmpi(column, "type") == 0 ||
                   strcmpi(column, "furnish") == 0){
                    printf("\nSort ascending (asc) or descending (dsc)? ");
                    scanf("%s", ascOrDsc);
                    if(strcmpi(ascOrDsc, "asc") == 0){
                        quickSortAsc(entry, column, 0, counter-1);
                        display(10, counter);
                    }
                    else if(strcmpi(ascOrDsc, "dsc") == 0){
                        quickSortDsc(entry, column, 0, counter-1);
                        display(10, counter);
                    }
                    else{
                        printf("\nInvalid choice.\n");
                    }
                }
                else{
                    printf("\nInvalid choice.\n");
                }

                getchar();
                printf("\nPress ENTER to proceed.....");getchar();
                break;

            //Export data
            case(4):
                counter = readFile(entry, 0);

                if(counter == -1){
                    printf("Failed to read the file.\n");
                    return 1;
                }

                printf("File name: ");
                scanf("%s", fileName);

                sprintf(withFormat, "%s.csv", fileName);

                indicator = exportTo(entry, withFormat, counter);

                if(indicator == -1){
                    printf("Failed to write to %s.\n", withFormat);
                    return 1;
                }

                printf("\nData successfully written to file %s!\n", withFormat);getchar();
                printf("\nPress ENTER to proceed.....");getchar();
                break;
        }

        system("cls");
    }while(choice != 5);

    printf("Goodbye!!!\n");getchar();
    printf("\nPress ENTER to proceed.....");getchar();
    return 0;
}
