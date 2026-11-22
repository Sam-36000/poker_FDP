#include <iostream>
#include <string>
#include <cmath>
#include <ctime>
#include <cstdlib>
using namespace std;


struct card{
	int numero;
	string palo;
};


void crear_mazo(card mazo[]){
	int i;
	string palos[4] = {"T","P","D","C"};	
	
	for(i=0;i<52;i++){
		if(i<13){
			mazo[i].numero = i+2;
			mazo[i].palo = palos[0];
		}	
		else if(i<26){
			mazo[i].numero = i-13+2;
			mazo[i].palo = palos[1];
		}
		else if(i<39){
			mazo[i].numero = i-26+2;
			mazo[i].palo = palos[2];
		}
		else if(i<52){
			mazo[i].numero = i-39+2;
			mazo[i].palo = palos[3];
		}
	}
}


void identificar_mano(card mano[]){
	int i,c_par{0},c_trio{0},c_poker{0},c_palo{0};
	
	int aux [13] = {0,0,0,0,0,0,0,0,0,0,0,0,0};
	int menor,mayor;

	for(i=0;i<5;i++){
    aux[mano[i].numero - 2]++;
	}
	
	cout << endl;
	for(i=0;i<13;i++){
		if(aux[i]==2){
			c_par++; 
		}
		if(aux[i]==3){
			c_trio++; 
		}
		if(aux[i]==4){
			c_poker++; 
		}
	}
	
	//escalera
	menor = mano[0].numero;
	for(i=0;i<5;i++){
		if(mano[i].numero<menor){
			menor = mano[i].numero;
		}
	}
	mayor = mano[0].numero;
	for(i=0;i<5;i++){
		if(mano[i].numero>mayor){
			mayor = mano[i].numero;
		}
	}
	
	bool es_escalera=false;
	//color
	
	for(i=0;i<5;i++){
		if(mano[i].palo==mano[0].palo){
			c_palo++;
		}
	}
	if(aux[0]==1 && aux[1]==1 && aux[2]==1 && aux[3]==1 &&aux[12]==1){
		es_escalera=true;
	}
	
	
	if(mayor-menor==4 && c_par==0 && c_trio==0 && c_poker == 0){
		es_escalera=true;
	}

	if(c_poker==1){
		cout << "es poker" << endl;
		return;
	}
	
	if(c_palo==5 && menor == 10 && es_escalera){
		cout << "es escalera real" << endl;
	
		return;
	}
	if(c_palo==5 && es_escalera){
		cout << "es escalera de color" << endl;
	
		return;
	}
	if(c_par==1 && c_trio==1){
		cout << "es full house" << endl;
		
		return;
	}
	
	if(c_palo==5){
		cout << "es color" << endl;
	
		return;
	}
	if(es_escalera){
		cout << "es escalera"<<endl;
		return;
	}
	if(c_par==2){
		cout << "es doble par" << endl;
		return;
	}
		
	if(c_trio==1){
		cout << "es trio" << endl;
		return;
	}
	if(c_par==1){
		cout << "es par" << endl;
		return;
	}
	
	cout << "es carta alta con valor " << mayor << endl;
	return;
	
}

void barajeo(card mazo[]) {
	
	int i=0,j;
	for (i=51;i>=0;i--){
		j = rand()%(i+1);
		card temp = mazo[i];
		mazo[i] = mazo[j];
		mazo[j] = temp;
	}
}

int main(){
	srand(time(NULL));
	int i;
	card mazo[52];
	crear_mazo(mazo);
	barajeo(mazo);
	cout << endl;
	card manos[5];
	for(i=0;i<5;i++){
		cout << mazo[i].palo<<mazo[i].numero << ";";
	}
	cout << endl; 
	for(i=0;i<5;i++){
		manos[i]=mazo[i];
	}
	
	identificar_mano(manos);
}