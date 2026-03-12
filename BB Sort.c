#include<stdio.h>
typedef  int keytype;
typedef  float othertype;
typedef struct{
	keytype key;
	othertype otherfields;
}recordtype;

void Swap(recordtype *x,recordtype *y){
	recordtype temp;
	temp = *x;
	*x=*y;
	*y= temp;
}

//sort chon
void selectionSort(recordtype a[], int n){
	int i,j,lowindex;
	keytype lowkey;
	for(i=0;i<=n-2;i++){
		lowkey = a[i].key;
		lowindex = i;
		for(j=i+1;j<=n-1;j++){
			if(a[j].key < lowkey){
				lowkey = a[j].key;
				lowindex = j;
			} 
			
		}
		Swap(&a[i],&a[lowindex]);
	}
}

//SX xen Insertion Sort
void IntertionSort(recordtype a[], int n){
	int i,j;
	for(i=1;i<=n-1;i++){
		j=i;
		while(j>0&& a[j].key < a[j-1].key){
			Swap(&a[j],&a[j-1]);
			j--;
		}
	}
}
//BB Sort
void BubbleSort(recordtype a[], int n){
	int i,j;
	for(i=0;i<=n-2;i++){
		for(j=n-1;j>=i+1;j--){
			if(a[j].key < a[j-1].key){
				Swap(&a[j],&a[j-1]);
			}
		}
	}
}
void Read_data(recordtype a[], int *n){
	FILE *f;
	f = fopen("data.txt","r");
	int i=0;
	if(f!=NULL){
		while(!feof(f)){
			fscanf(f,"%d %f",&a[i].key, &a[i].otherfields);
			i++;
		}
	}else 
		printf("Loi mo file\n");
	fclose(f);
	*n=i;
}
void Print_data( recordtype a[], int n){
	int i;
	for(i=0;i<n;i++){
		printf("%3d %5d %8.2f\n",i+1,a[i].key,a[i].otherfields);
	}
}
int main(){
	recordtype a[100];
	int n;
	printf("Thuat Toan Bubble Sort\n\n");
	Read_data(a,&n);
	printf("Du Lieu Truoc Khi Sap Xep: \n");
	Print_data(a,n);
	BubbleSort(a,n);
	printf("Du Lieu Sau Khi Sap Xep: \n");
	Print_data(a,n);
	return 0;
}
