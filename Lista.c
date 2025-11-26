//Paso A1. Creación de la estructura y funciones básicas
#include<stdio.h>
#include<stdlib.h>

typedef struct Nodo{
	int dato;
	struct Nodo* siguiente;
}Nodo;

Nodo* crearNodo(int valor){ //Funcion encargada de crear Nodo
	Nodo* nuevo= (Nodo*)malloc(sizeof(Nodo)); //Aqui reservamos dinamicamente  el espacio del nuevo nodo
	if (nuevo==NULL){
		printf("\nNo se reservo memoria");
		return NULL;
	}
	
	nuevo->dato=valor;
	nuevo->siguiente=NULL;//Necesario para que ultimo elemento apunte a NULL indicando fin
	printf("\nElemento agregado\nDireccion: %p\nValor=%d",(void*)nuevo,nuevo->dato);
	return nuevo; //Funcion que retorna Nodo*	
}

//Operaciones
void insertarInicio (Nodo**head,int valor){//Argumento head por que head apunta siempre al primer elemento
	Nodo* nuevo= crearNodo(valor); 
	if(nuevo==NULL)
	return;//Si no se reserva no hacemos nada y conservamos head que teniamos
	nuevo->siguiente=*head; //Antigua head es el siguiente de nuestro nuevo elemento
	//Si lista esta vacia head=Null por lo que sig de nuevo =NULL
	*head=nuevo;//Ahora head apunta a nuevo elemento y head tendra direccion de memroia en vez de null
	printf("\nElemento=%d, insertado al inicio",nuevo->dato);
}

void recorrer(Nodo*head){//Partimos de head, aqui no usamos doble asterisco para que no se modifique lista
	if(head==NULL){
		printf("\nLista vacia");
		return;
	}
	printf("\nElementos\n");
	
	while(head!=NULL){
		printf("[%d] ",head->dato);
		head=head->siguiente; //Esto no modifica valores solo los copia
	}
}
int eliminar(Nodo **head, int valor){//Doble apuntador para eliminar de verdad
	if(*head==NULL){
		printf("\nLista vacia");
		return 0;
	} //Para no modificar lista tenemos que usar un Nodo* antecesor y otro sucesor , ya que al eliminar el de en medio estos dos se unen
	Nodo*cur=*head;//Actual
	Nodo*prev=NULL;//Predecesor, no hay predecesor de head
	while(cur!=NULL){//Aqui usamos cur por que en cada iteracion cur=cur->siguiente, guarda direccion en su nombre ya que es un apuntador tambien
		if(cur->dato==valor){
			if (prev == NULL) {//El elemento se encuentra en head por lo que solo recorremos head al siguiente
              *head = cur->siguiente;  // mover HEAD al siguiente 
		}
		else{
			prev->siguiente=cur->siguiente;//Caso elemento que no esta al inicio
		} //Aqui unimos el anterior y al siguiente del eliminado
		printf("\nValor:%d encontrado y eliminado",cur->dato);
		free(cur); //Liberamos espacio de nodo
		return 1; //Exito
	}
	prev=cur;	//Aqui usamos nodo prev para guardarlo en aux y avanzar
	cur=cur->siguiente; //Avanzamos al siguiente elemento;
	
	}
}	

void liberarAll(Nodo**head){//Para eliminar elementos tenemos que ir nodo por nodo free(actual)
	Nodo*cur=*head; //Siempre trabajar con nodo aux
	while(cur!=NULL){//En el ultimo elemento cur=NULL por lo que ya no entrara indicando fin de lista
		Nodo*siguiente=cur->siguiente;
		free(cur);//Liberar memoria reservada , pero cur sigue guardando direccion
		cur=siguiente;
	}
	printf("\nMemoria liberada");
	*head=NULL;//Condicion de list vacia
}
	//Paso A2. Inserción
	/*1. Pide al usuario cuántos valores desea insertar.
	2. Inserta cada nuevo nodo al inicio de la lista.
	3. Muestra el contenido después de cada inserción.
	*/
	//Operaciones en principal,Insertar Y MOSTRAR, mostrar,eliminar
int main (){
	
	Nodo*head=NULL;
	int valor,op;
	printf("\nLista inicializada(vacia)");
	printf("\nOPERACIONES");
	printf("\n1.-Insertar al inicio\n2.-Mostrar\n3.-Eliminar\n4.-Liberar toda la lista\n");
	scanf("%d",&op);
	
	while(op!=0){
	switch(op){

		case 1:
			printf("\nValor a ingresar: ");
			scanf("%d",&valor);
			insertarInicio(&head,valor); //Pasamos &head para que puntero sea tratado por referencia 
			recorrer(head);
		break;
		case 2:
			
			printf("\nMostrando lista\n");
			recorrer(head); //Pasamos cabeza por valor para que no modifique la lista 
		
		break;
		case 3:
			printf("\nQue valor desea eliminar:");
			scanf("%d",&valor);
			if(!eliminar(&head,valor))
			printf("\nValor no encontrado");
		break;
		
		case 4:
			
			liberarAll(&head);
		break;
		
		
	}
	printf("\nRealizar otra operacion_Salir con 0\n");
	scanf("%d",&op);
}

	
	
	return 0;
}	
		

