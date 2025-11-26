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
void insertarInicio(Nodo** head, int valor) {
    Nodo* nuevo = crearNodo(valor);
    if (nuevo == NULL) return;

    if (*head == NULL) {
        // Lista vacía: el nodo se apunta a sí mismo
        nuevo->siguiente = nuevo;
        *head = nuevo;
    } else {
        // Buscar el último nodo (el que apunta a head)
        Nodo* temp = *head;
        while (temp->siguiente != *head) { 
            temp = temp->siguiente;
        }
        //Si no está vacía: el nuevo nodo apunta a la cabeza y el último nodo apunta al nuevo.
        // Enlazar nuevo nodo
        nuevo->siguiente = *head; //El ultimo elemento tiene que apuntar ahora al neuvo nodo
        temp->siguiente = nuevo;
        *head = nuevo; // Nuevo nodo es la nueva cabeza
    }
    printf("\nElemento=%d insertado al inicio", nuevo->dato);
}

void recorrer(Nodo* head) {
    if (head == NULL) {
        printf("\nLista vacía");
        return;
    }
    printf("\nElementos:\n");
    Nodo* temp = head;
    do {
        printf("[%d] ", temp->dato);
        temp = temp->siguiente;
    } while (temp != head);
    printf("\n");
}

int eliminar(Nodo **head, int valor) {
    if (*head == NULL) {
        printf("\nLista vacía");
        return 0;
    }

    Nodo *cur = *head;
    Nodo *prev = NULL;

    do {
        if (cur->dato == valor) {
            // Caso único nodo
            if (cur->siguiente == cur) {
                *head = NULL;
            } else if (prev == NULL) {
                // Eliminar cabeza: buscar último para actualizar enlace
                Nodo *ultimo = *head;
                while (ultimo->siguiente != *head) {
                    ultimo = ultimo->siguiente;
                }
                ultimo->siguiente = cur->siguiente;
                *head = cur->siguiente;
            } else {
                prev->siguiente = cur->siguiente;
            }
            printf("\nValor %d encontrado y eliminado", cur->dato);
            free(cur);
            return 1;
        }
        prev = cur;
        cur = cur->siguiente;
    } while (cur != *head); // Detener cuando volvemos a la cabeza

    return 0; // No encontrado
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
