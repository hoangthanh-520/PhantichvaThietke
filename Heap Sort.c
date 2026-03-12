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
//Quick Sort
//Cai dat FindFivot
int FindFivot(recordtype a[],int i,int j){
	keytype firstkey;
	int k;
	k = i+1;
	firstkey = a[i].key;
	while(k<=j && a[k].key == firstkey)
		k++;
	if(k>j)
		return -1;
	if(a[k].key < firstkey)
		return k;
	return i;
}
//Phan hoach Partition
int Partition(recordtype a[],int i,int j, keytype pivot){
	int L,R;
	L=i;
	R=j;
	while(L<=R){
		while(a[L].key <= pivot)
			L++;
		while(a[R].key > pivot)
			R--;
		if(L<R) Swap(&a[L],&a[R]);
	}
	return L;
}
//Ham Quick Sort Bien The
void QuickSort(recordtype a[], int i,int j){
	keytype pivot;
	int pivotindex,k;
	pivotindex = FindFivot(a,i,j);
	if(pivotindex != -1){
		pivot = a[pivotindex].key;
		k = Partition(a,i,j,pivot);
		QuickSort(a,i,k-1);
		QuickSort(a,k,j);
	}
}
//Heap Sort
//Push down
void PushDown(recordtype a[],int first,int last){
	int r = first;
	while(r <= (last-1)/2){
		if(last == 2*r+1){//r chi co con trai
			if(a[r].key < a[last].key){
				Swap(&a[r],&a[last]);
			}
			r = last;
		}else{
			if(a[r].key > a[2*r+1].key && a[2*r+1].key <= a[2*r+2].key){// muoi tu be -> lon doi dau (>,<=)
				Swap(&a[r],&a[2*r+1]);
				r = 2*r+1;
			}else{
				if(a[r].key > a[2*r+2].key){ // muoi tu be -> lon doi dau (>)
					Swap(&a[r], &a[2*r+2]);
					r = 2*r+2;
				}else{
					r = last;
				}
			}
		}
	}
}
// Ham Heap Sort
void HeapSort(recordtype a[], int n){
	int i;
	for(i=(n-2)/2;i>=0;i--){
		PushDown(a,i,n-1);
	}
	for(i = n-1;i>=2;i--){
		Swap(&a[0],&a[i]);
		PushDown(a,0,i-1);
	}
	Swap(&a[0],&a[1]);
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
	int i,j;
	printf("Thuat Toan Bubble Sort\n\n");
	Read_data(a,&n);
	printf("Du Lieu Truoc Khi Sap Xep: \n");
	Print_data(a,n);
	HeapSort(a,n);//dau->cuoi
	printf("Du Lieu Sau Khi Sap Xep: \n");
	Print_data(a,n);
	return 0;
}
