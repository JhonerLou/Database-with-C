#include <stdio.h>
#include <string.h>
#include<stdlib.h>
#define LOCATION "Location"
#define CITY "City"
#define TYPE "Type"
#define FURNISH "Furnish"
#define PRICE "Price"
#define ROOMS "Rooms"
#define BATHROOMS "Bathrooms"
#define CARPARK "Carpark"

int dataCount = 0; //menghitung jumlah data setiap discan
const int MAX_CHAR_LENGTH = 200; //jumlah char yang bisa digunakan
const int MAX_DATA_AMOUNT = 4500; //maximal data dalam struct
const char* COLUMN_NAMES[] = {LOCATION,CITY,PRICE,ROOMS,BATHROOMS,CARPARK,TYPE,FURNISH};

struct data {
    char location[MAX_CHAR_LENGTH];
    char city[MAX_CHAR_LENGTH];
    long long int price;
    int rooms;
    int bathroom;
    int carpark;
    char type[MAX_CHAR_LENGTH];
    char furnish[MAX_CHAR_LENGTH];
} dataArray[MAX_DATA_AMOUNT];

struct data Found[MAX_DATA_AMOUNT];
void mainMenu() { //opsi data
    printf("What do you want to do?\n");
    printf("1. Display Data\n");
    printf("2. Search Data\n");
    printf("3. Sort Data\n");
    printf("4. Export Data\n");
    printf("5. Exit\n");
}
int validate_column(char *column) //check apakah kata yang diinput sama dengan salah satu kolom
{
    for(int i = 0; i < 8; i++)
    {
        if(strcmp(column,COLUMN_NAMES[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
} 
int compareTwoString(data data1, data data2, char *key) //banding string
{
    if(strcmp(key,LOCATION) == 0)
    {
        return strcmp(data1.location,data2.location);
    }else if(strcmp(key,CITY) == 0)
    {
        return strcmp(data1.city,data2.city);
    }else if(strcmp(key,TYPE) == 0)
    {
        return strcmp(data1.type,data2.type);
    }else if(strcmp(key,FURNISH) == 0)
    {
        return strcmp(data1.furnish,data2.furnish);
    }
    return 0;
}
int compareTwoNumber(data data1, data data2, char *key) //untuk banding 2 angka
{
    if(strcmp(key,PRICE) == 0)
    {
        return data1.price - data2.price;
    }else if(strcmp(key,ROOMS) == 0)
    {
        return data1.rooms - data2.rooms;
    }else if(strcmp(key,BATHROOMS) == 0)
    {
        return data1.bathroom - data2.bathroom;
    }else if(strcmp(key,CARPARK) == 0)
    {
        return data1.carpark - data2.carpark;
    }
    return 0;
}
//Sorting string
void sortMergeString(struct data* arr,int low,int high, int mid, char *key, int invert)
{

    int subArrOne = mid - low + 1;
    int subArrTwo = high-mid;
    struct data leftArr[subArrOne];
    struct data rightArr[subArrTwo];
    for(int i =0;i<subArrOne;i++)
    {
        leftArr[i] = arr[low+i];
    }
    for(int i =0;i<subArrTwo;i++)
    {
        rightArr[i] = arr[mid+i + 1];
    }
    int subArrOneIndx =0, subarrTwoIndx = 0;
    int index = low;
    while(subArrOneIndx < subArrOne && subarrTwoIndx < subArrTwo)
    {
        if(invert * compareTwoString(leftArr[subArrOneIndx],rightArr[subarrTwoIndx],key) < 0)
        {
            arr[index++] = leftArr[subArrOneIndx++];
        }
        else{
            arr[index++] = rightArr[subarrTwoIndx++];
        }
    }
    while(subArrOneIndx < subArrOne)
    {
        arr[index++] = leftArr[subArrOneIndx++];
    }
    while(subarrTwoIndx < subArrTwo)
    {
        arr[index++] = rightArr[subarrTwoIndx++];
    }
}


void mergeSortString(struct data* arr, int low, int high, char *key, int invert)
{
    if(low == high){return;}
    int mid = low + (high-low)/2;
    mergeSortString(arr,low,mid,key,invert);
    mergeSortString(arr,mid+1,high,key,invert);
    sortMergeString(arr,low,high,mid,key,invert);
}

void sortMergeNumber(struct data* arr,int low,int high, int mid, char *key, int invert)
{

    int subArrOne = mid - low + 1;
    int subArrTwo = high-mid;
    struct data leftArr[subArrOne];
    struct data rightArr[subArrTwo];
    for(int i =0;i<subArrOne;i++)
    {
        leftArr[i] = arr[low+i];
    }
    for(int i =0;i<subArrTwo;i++)
    {
        rightArr[i] = arr[mid+i + 1];
    }
    int subArrOneIndx =0, subarrTwoIndx = 0;
    int index = low;
    while(subArrOneIndx < subArrOne && subarrTwoIndx < subArrTwo)
    {
        if(invert * compareTwoNumber(leftArr[subArrOneIndx],rightArr[subarrTwoIndx],key) < 0)
        {
            arr[index++] = leftArr[subArrOneIndx++];
        }
        else{
            arr[index++] = rightArr[subarrTwoIndx++];
        }
    }
    while(subArrOneIndx < subArrOne)
    {
        arr[index++] = leftArr[subArrOneIndx++];
    }
    while(subarrTwoIndx < subArrTwo)
    {
        arr[index++] = rightArr[subarrTwoIndx++];
    }
}

void mergeSortNumber(struct data* arr, int low, int high, char *key, int invert)
{
    if(low == high){return;}
    int mid = low + (high-low)/2;
    mergeSortNumber(arr,low,mid,key,invert);
    mergeSortNumber(arr,mid+1,high,key,invert);
    sortMergeNumber(arr,low,high,mid,key,invert);
}
void displayData(data *dataArray, int rows)
{
    printf("%-20s\t%-20s\t%-10s\t%-10s\t%-10s\t%-10s\t%-10s\t%-10s\n",
                        "Location", "City", "Price", "Rooms", "Bathrooms", "Carpark", "Type", "Furnish");
                for (int i = 0; i < rows; i++)
                {
                    printf("%-20s\t%-20s\t%-10lld\t%-10d\t%-10d\t%-10d\t%-10s\t%-10s\n",
                        dataArray[i].location, dataArray[i].city, dataArray[i].price, dataArray[i].rooms, dataArray[i].bathroom,
                        dataArray[i].carpark, dataArray[i].type, dataArray[i].furnish);
                }
}

int main() {
    int num;
    
do {
    FILE *fp = fopen("file.csv", "r");
    char tittleString[9000]; 
    fscanf(fp, "%[^\n]\n", tittleString); // Unused string
    while ((fscanf(fp, "%[^,],%[^,],%lld,%d,%d,%d,%[^,],%s\n",
                   dataArray[dataCount].location, dataArray[dataCount].city,
                   &dataArray[dataCount].price, &dataArray[dataCount].rooms,
                   &dataArray[dataCount].bathroom, &dataArray[dataCount].carpark,
                   dataArray[dataCount].type, dataArray[dataCount].furnish)) == 8) {
        dataCount++;
    }
    
    mainMenu();
    printf("Your choice: ");
    scanf("%d", &num);

    switch (num) {
        case 1: { //menampilkan data pada soal pertama
            int row;
            printf("Number of Rows: ");
            scanf("%d", &row);
			printf("%-20s\t%-20s\t%-10s\t%-10s\t%-10s\t%-10s\t%-10s\t%-10s\n",
                        "Location", "City", "Price", "Rooms", "Bathrooms", "Carpark", "Type", "Furnish");
            for (int i = 0; i < row; i++) {
                printf("%-20s\t%-20s\t%-10lld\t%-10d\t%-10d\t%-10d\t%-10s\t%-10s\n",
                       dataArray[i].location, dataArray[i].city, dataArray[i].price,
                       dataArray[i].rooms, dataArray[i].bathroom, dataArray[i].carpark,
                       dataArray[i].type, dataArray[i].furnish);
            }

            break;
        }

        case 2: { //mencari data berdasarkan kolom
		
			int foundCount = 0;
			char searchQuery[MAX_CHAR_LENGTH];
			printf("Choose Column: ");
			scanf("%s", searchQuery);
			while (!validate_column(searchQuery)) {
				printf("Invalid column\n");
        		printf("Choose Column: ");
        		scanf("%s", searchQuery);
    		}
			if(strcasecmp(searchQuery, "LOCATION") == 0){
    			char searchTarget[MAX_CHAR_LENGTH];
    			printf("What data do you want to find? ");
   				scanf("%s", searchTarget);
    			for(int i = 0; i < dataCount; i++){
        			if(strcasecmp(dataArray[i].location, searchTarget) == 0){
            			Found[foundCount++] = dataArray[i];
        			}
    			}
			}
			else if(strcasecmp(searchQuery, "CITY") == 0){
    			char searchTarget[MAX_CHAR_LENGTH];
    			printf("What data do you want to find? ");
    			scanf("%s", searchTarget);
    			for(int i = 0; i < dataCount; i++){
        			if(strcasecmp(dataArray[i].city, searchTarget) == 0){
            			Found[foundCount++] = dataArray[i];
       				}
    			}
			}

			else if(strcasecmp(searchQuery, "PRICE") == 0){
    			long long int searchTargetNum;
    			printf("What data do you want to find? ");
    			scanf("%lld", &searchTargetNum);
    			for(int i = 0; i < dataCount; i++){
        			if(dataArray[i].price == searchTargetNum){
            			Found[foundCount++] = dataArray[i];
        			}
				}			
			}
			else if(strcasecmp(searchQuery, "ROOMS") == 0){
    			long long int searchTargetNum;
    			printf("What data do you want to find? ");
    			scanf("%lld", &searchTargetNum);
    			for(int i = 0; i < dataCount; i++){
        			if(dataArray[i].rooms == searchTargetNum){
            			Found[foundCount++] = dataArray[i];
        			}
				}			
			}
			else if(strcasecmp(searchQuery, "BATHROOM") == 0){
    			long long int searchTargetNum;
    			printf("What data do you want to find? ");
    			scanf("%lld", &searchTargetNum);
    			for(int i = 0; i < dataCount; i++){
        			if(dataArray[i].bathroom == searchTargetNum){
            			Found[foundCount++] = dataArray[i];
        			}
				}			
			}
			else if(strcasecmp(searchQuery, "CARPARK") == 0){
    			long long int searchTargetNum;
    			printf("What data do you want to find? ");
    			scanf("%lld", &searchTargetNum);
    			for(int i = 0; i < dataCount; i++){
        			if(dataArray[i].carpark == searchTargetNum){
            			Found[foundCount++] = dataArray[i];
        			}
				}			
			}
			else if(strcasecmp(searchQuery, "TYPE") == 0){
    			char searchTarget[MAX_CHAR_LENGTH];
    			printf("What data do you want to find? ");
   				scanf("%s", searchTarget);
    			for(int i = 0; i < dataCount; i++){
        			if(strcasecmp(dataArray[i].type, searchTarget) == 0){
            			Found[foundCount++] = dataArray[i];
        			}
    			}
			}
			else if(strcasecmp(searchQuery, "FURNISH") == 0){
    			char searchTarget[MAX_CHAR_LENGTH];
    			printf("What data do you want to find? ");
   				scanf("%s", searchTarget);
    			for(int i = 0; i < dataCount; i++){
        			if(strcasecmp(dataArray[i].furnish, searchTarget) == 0){
            			Found[foundCount++] = dataArray[i];
        			}
    			}
			}

			if(foundCount == 0){ //setelah ketemu target, maka akan ditampilkan
    			printf("data invalid!\n");
    			return 0;
			}else{
    			for(int i = 0; i < foundCount; i++){
        			printf("%-20s\t%-20s\t%-10lld\t%-10d\t%-10d\t%-10d\t%-10s\t%-10s\n",
               			Found[i].location, Found[i].city, Found[i].price,
               			Found[i].rooms, Found[i].bathroom, Found[i].carpark,
               			Found[i].type, Found[i].furnish);
    			}
			}
            break;
		}
		case 3:{  //sorting data berdasarkan kolom
			    char searchQuery[MAX_CHAR_LENGTH],searchTarget[MAX_CHAR_LENGTH];
    		long long int searchTargetNum;
    		while(true){
        		printf("Choose column: " );
        		scanf("%s",searchQuery);
        		if(validate_column(searchQuery))
        	{
            break;
        }
        printf("Invalid column\n");
    }
            int invert = 1;
        char invertStr[10];
        while(true){
        printf("Sort ascending or descending? ");
        scanf("%s",invertStr);
        if(strcmp(invertStr,"ascending") == 0 || strcmp(invertStr,"descending") == 0)
        {
            break;
        }
        }
        if(strcmp(invertStr,"descending") == 0)
        {
            invert = -1;
        }
        if(strcmp(searchQuery,LOCATION) == 0 || strcmp(searchQuery,CITY) == 0 || strcmp(searchQuery,TYPE) == 0 || strcmp(searchQuery,FURNISH) == 0)
        {
            mergeSortString(dataArray,0,dataCount-1,searchQuery,invert);
        }else{
            mergeSortNumber(dataArray,0,dataCount-1,searchQuery,invert);
        }
        printf("Data sorted\n");
        displayData(dataArray,dataCount > 10 ? 10 : dataCount);
   			break;
		}
		case 4:{ //menyimpan data dalam file bentun csv
			char fileName[MAX_CHAR_LENGTH];
    		char extension[] = ".csv";
    		printf("File name: ");
    		scanf("%s",fileName);
    		strcat(fileName, extension);
    		FILE *writeFile = fopen(fileName,"w");
    		fprintf(writeFile, "%s,%s,%s,%s,%s,%s,%s,%s\n",LOCATION,CITY,PRICE,ROOMS,BATHROOMS,CARPARK,TYPE,FURNISH);
    		for(int i = 0; i < dataCount; i++){
        		fprintf(writeFile, "%s,%s,%lld,%d,%d,%d,%s,%s\n",dataArray[i].location,dataArray[i].city,dataArray[i].price,dataArray[i].rooms,dataArray[i].bathroom,dataArray[i].carpark,dataArray[i].type,dataArray[i].furnish);
    		}
    		printf("Data successfully written to file %s\n",fileName);
			break;
		}
        case 5: { //jika user memilih untuk keluar
            system("cls");
            printf("Bye!\n");
            break;
        }

        default:{ //jika user tidak input dari opsi 1-5
            printf("Invalid choice. Please choose a valid option.\n");
			break;
		}
    }


    fclose(fp);
}while (num != 5);

	return 0;
}
//struct SearchResult{
//    data *data;
//    int count;
//};
//
//SearchResult searchStringTarget(data *dataArray, char *query, char *target) {
//    int foundCount = 0;
//    data Found [MAX_DATA_AMOUNT];
//    for (int i = 0; i < MAX_DATA_AMOUNT; i++) {
//        if (strcmp(query, LOCATION) == 0) {
//            if (strcmp(dataArray[i].location, target) == 0) {
//                foundData[foundCount++] = dataArray[i];
//                foundCount++;
//            }
//        } else if (strcmp(query, CITY) == 0) {
//            if (strcmp(dataArray[i].city, target) == 0) {
//                foundData[foundCount] = dataArray[i];
//                foundCount++;
//            }
//        } else if (strcmp(query, TYPE) == 0) {
//            if (strcmp(dataArray[i].type, target) == 0) {
//                foundData[foundCount] = dataArray[i];
//                foundCount++;
//            }
//        } else if (strcmp(query, FURNISH) == 0) {
//            if (strcmp(dataArray[i].furnish, target) == 0) {
//                foundData[foundCount] = dataArray[i];
//                foundCount++;
//            }
//        }
//    }
//    SearchResult searchRes;
//    searchRes.data = foundData;
//    searchRes.count = foundCount;
//
//    return searchRes;
//}
//
//SearchResult searchNumberTarget(data *dataArray, char *query, long long int target){
//    int foundCount = 0;
//    data foundData[MAX_DATA_AMOUNT];
//    for(int i = 0; i < MAX_DATA_AMOUNT; i++)
//    {
//        if(strcmp(query,PRICE) == 0)
//        {
//            if(dataArray[i].price == target)
//            {
//                foundData[foundCount++] = dataArray[i];
//            }
//        }else if(strcmp(query,ROOMS) == 0)
//        {
//            if(dataArray[i].rooms == target)
//            {
//                foundData[foundCount] = dataArray[i];
//                foundCount++;
//            }
//        }else if(strcmp(query,BATHROOMS) == 0)
//        {
//            if(dataArray[i].bathroom == target)
//            {
//                foundData[foundCount] = dataArray[i];
//                foundCount++;
//            }
//        }else if(strcmp(query,CARPARK) == 0)
//        {
//            if(dataArray[i].carpark == target)
//            {
//                foundData[foundCount] = dataArray[i];
//                foundCount++;
//            }
//        }
//    }
//    SearchResult searchRes;
//    searchRes.data = foundData;
//    searchRes.count = foundCount;
//
//    return searchRes;
//}
//            if (strcmp(searchQuery, LOCATION) == 0 || strcmp(searchQuery, CITY) == 0 ||
//                strcmp(searchQuery, TYPE) == 0 || strcmp(searchQuery, FURNISH) == 0) {
//                printf("What data do you want to find? ");
//                scanf("%s", searchTarget);
//                if(strcmp(searchTarget,LOCATION)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//				else if(strcmp(searchTarget,CITY)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//				else if(strcmp(searchTarget,TYPE)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//				else if(strcmp(searchTarget,FURNISH)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//            }
//			else {
//                printf("What data do you want to find? ");
//                scanf("%lld", &searchTargetNum);
//                if(strcmp(searchTarget,PRICE)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//				else if(strcmp(searchTarget,ROOMS)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//				else if(strcmp(searchTarget,BATHROOMS)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//				else if(strcmp(searchTarget,CARPARK)==0){
//                	for(int i = 0;i<MAX_DATA_AMOUNT;i++){
//                		Found[foundCount++] = dataArray[i];
//					}
//				}
//                
//				if (foundCount == 0) {
//                    printf("Not found\n");
//                    return 0;
//                } else {
//                    printf("Data found. Detail of data:\n");
//                    for(int i = 0; i < foundCount;i++){
//                    printf("%-20s\t%-20s\t%-10lld\t%-10d\t%-10d\t%-10d\t%-10s\t%-10s\n",
//                       Found[i].location, Found[i].city,Found[i].price,
//                      Found[i].rooms, Found[i].bathroom, Found[i].carpark,
//                       Found[i].type, Found[i].furnish);
//                    	
//					}
//            	}
//                }
    
