//dslk don sinh vien;
#include<stdlib.h>
#include<stdio.h>
#include<string.h>
typedef struct{
	char hoTen[30];
	int masv;
	float d1,d2,d3;
}Data;
typedef struct tagNode{
	Data infor;
	struct tagNode*link;
	
}Node;
typedef struct{
	Node*pH;
	Node*pT;
	int spt;
}LList;
//khoi tao danh sach rong
void initList(LList*L){
	L->pH=NULL;
	L->pT=NULL;
	L->spt=0;
}
//kiem tra danh sach rong day
int emptyList(LList L){
	return (L.spt==0);
}
void insertDau(LList*L,Data x){//them dau
	Node*pp;
	pp=(Node*)malloc(sizeof(Node));
	pp->infor=x;
	pp->link=NULL;
	if(emptyList(*L)){
		L->pH=pp;
		L->pT=pp;
	}else{
		pp->link=L->pH;
		L->pH=pp;
	}
	L->spt++;
}
void insertCuoi(LList*L,Data x){//them cuoi
	Node*pp;
	pp=(Node*)malloc(sizeof(Node));
	pp->infor=x;
	pp->link=NULL;
	if(emptyList(*L)){
		L->pH=pp;
		L->pT=pp;
	}else{
		L->pT->link=pp;
		L->pT=pp;
	}
	L->spt++;
}
void insertSau(LList*L,Node*q,Data x){//them sau
	Node*pp;
	if(q==NULL){
		return;
	}else{
		pp=(Node*)malloc(sizeof(Node));
		pp->infor=x;
		pp->link=q->link;
		q->link=pp;
		if(q==L->pT){
			L->pT=pp;
		}
		L->spt++;
	}
}
void chen_tang(LList*L,Data x){//chen theo masv
	Node*pp=L->pH,*q;
	while(pp!=NULL && pp->infor.masv<x.masv){
		q=pp;
		pp=pp->link;
	}
	if(pp==L->pH){
		insertDau(L,x);
	}else{
		insertSau(L,q,x);
	}
	}
void tach(LList L,LList*L1,LList*L2){// tach ds
	initList(L1);
	initList(L2);
	Node*pp=L.pH;
	while(pp!=NULL){
		if(pp->infor.d1>8 && pp->infor.d2>8 && pp->infor.d3>8){
			insertDau(L1,pp->infor);//duoc hoc bong 
		}else{
			insertDau(L2,pp->infor);
		}
		pp=pp->link;
	}
}
void ghep(LList*L,LList L1,LList L2){
	initList(L);
	Node*p1=L1.pH;
	Node*p2=L2.pH;
	if(L1.spt<L2.spt){
		while(p1!=NULL){
			insertDau(L,p1->infor);
			insertDau(L,p2->infor);
			p1=p1->link;
			p2=p2->link;
		}
		while(p2!=NULL){
			insertDau(L,p2->infor);
			p2=p2->link;
		}
	}else{
		while(p2!=NULL){
			insertDau(L,p1->infor);
			insertCuoi(L,p2->infor);
			p1=p1->link;
			p2=p2->link;
		}
		while(p1!=NULL){
			insertDau(L,p1->infor);
			p1=p1->link;
		}
	}
}
void xoaDau(LList*L){
	Node*pp;
	if(emptyList(*L)){
		return;
	}else{
		pp=L->pH;
		L->pH=pp->link;
		free(pp);
		L->spt--;
		if(L->pH==NULL){
			L->pT=NULL;
		}
	}
}
void xoaSau(LList*L,Node*q){
	Node*pp;
	if(q==NULL||q->link==NULL){
		return;
	}else{
		pp=q->link;
		if(L->pT==q->link){
			L->pT=q;
		}
		q->link=pp->link;
		free(pp);
		L->spt--;
	}
}
void xoaTheoTen(LList*L,char k[30]){
	Node*pp=L->pH,*q;
	while(pp!=NULL && !strstr(pp->infor.hoTen,k)){//&& (pp->infor.masv!=masv)
		q=pp;
		pp=pp->link;
	}
	if(NULL==pp){
		return;
	}else{
		if(pp==L->pH){
			xoaDau(L);
		}else{
			xoaSau(L,q);
		}
	}
}
void nhap(Data*x){
	printf("Nhap ma sv:");
	scanf("%d",&(x->masv));
	if(x->masv>0){
		printf("\nNhap ho ten sv:");
		scanf("%s",(x->hoTen));
		printf("\nNhap diem 1:");
		scanf("%f",&(x->d1));
		printf("\nNhap diem 2:");
		scanf("%f",&(x->d2));
		printf("\nNhap diem 3:");
		scanf("%f",&(x->d3));
	}
}
void in(Data x){
	printf("Ten: %s, Ma sinh vien: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n",x.hoTen,x.masv,x.d1,x.d2,x.d3);
}
void processList(LList L){//neu co * thi dung ->, khong thi .
	Node*pp=L.pH;
	while(pp!=NULL){
		in(pp->infor);//in du lieu trong node
		pp=pp->link;
	}
}
int main(){
	LList L,L1,L2,L3;
	int kt=0;
	Node*p;
	Data x;
	int chon;
	initList(&L);
	initList(&L1);
	initList(&L2);
	initList(&L3);
	
	do{
		printf("1:Them vao dau danh sach\n");
		printf("2:Them vao cuoi danh sach\n");
		printf("3:Them nut moi sau 1 nut khac theo ma sv\n");
		printf("4:Tach danh sach sinh vien co hoc bong\n");
		printf("5:Ghep\n");
		printf("6:Chen tang\n");
		printf("7:Xoa dau\n");
		printf("8:Xoa sau theo ho ten\n");
		printf("9:Duyet danh sach\n");
		printf("0:Thoat\n");
		
		printf("Chon:");
		scanf("%d",&chon);
		switch(chon){
			case 1:
				printf("\nNhap thong tin sinh vien can them\n");
				nhap(&x);
				if(x.masv>0){
					insertDau(&L,x);
				}
				break;
			case 2:
				printf("\nNhap thong tin sinh vien can them\n");
				nhap(&x);
				if(x.masv>0){
					insertCuoi(&L,x);
				}
				break;
			case 3:
				int masv;
				printf("\nNhap thong tin sinh vien can them\n");
				nhap(&x);
				if(x.masv>0){
					printf("\nNhap ma sinh vien cua nut muon them sau\n");
					scanf("%d",&masv);
					p=L.pH;
					while(p!=NULL && (p->infor.masv!=masv)){
						p=p->link;
					}
					if(p!=NULL){
						insertSau(&L,p,x);
					}else{
						printf("Khong thay sinh vien co ma %d\n",masv);
					}
				}
				break;
			case 4:
				tach(L,&L1,&L2);
				kt=1;
				printf("\nDanh sach 1\n");
				if(L1.spt==0){
					printf("Khong co sinh vien nao\n");
				}else{
					processList(L1);
				}
				printf("\nDanh sach 2\n");
				if(L2.spt==0){
					printf("Khong co sinh vien nao\n");
				}else{
					processList(L2);
				}
				break;
			case 5:
				if(kt==1){
					ghep(&L,L1,L2);//tham phai theo thu tu tham so o ghep()
					printf("\nDanh sach da ghep\n");
					processList(L3);
				}else{
					printf("\nChua co danh sach tach\n");
				}
				break;
			case 6:
				printf("\nNhap thong tin sinh vien can chen\n");
				nhap(&x);
				if(x.masv>0){
					chen_tang(&L,x);
				}
				break;
			case 7:
				xoaDau(&L);
				break;
			case 8:
				char ten[30];
				printf("\nNhap ho ten sinh vien can xoa\n");
				scanf("%s",ten);
				xoaTheoTen(&L,ten);
				break;
			case 9:
				printf("\nDanh sach sinh vien\n");
				processList(L);
				break;
			case 0:
				printf("\nCLOSED!\n");
				break;
			default:
				printf("Lua chon lai");
				break;		
		}
		if(chon==1||chon==2||chon==3||chon==5||chon==6||chon==7||chon==8){
			printf("\nDanh sach hien tai\n");
			processList(L);
		}
	}while(chon!=0);
}


