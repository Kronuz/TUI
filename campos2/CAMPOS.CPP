#include "ventanas.h"
#include "utils.h"
#include <iostream.h> //BORRAR
#include <alloc.h>    //BORRAR
#include <conio.h>    //BORRAR

typedef CDesk tipo;
void main() {
textcolor(LIGHTGRAY);
textbackground(BLACK);
clrscr();
tipo *V;
  V=new tipo;
  if(!V) Terminate(1);
  ////////// MENU DE SISTEMA  (1-4)
  V->CreateMenu(MF_ENABLED,   1,"&ð","Comandos de sistema",1);
  V->CreateMenu(MF_ENABLED,   2,"&Redibujar","Redibuja el escritorio",2);
  V->CreateMenu(MF_SEPARATOR, 3,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,   4,"C&errar programa","Sale al DOS",2);
  ////////// MENU DATOS (5-9)
  V->CreateMenu(MF_ENABLED,   5,"&Datos","Modificacion de los datos",1);
  V->CreateMenu(MF_ENABLED,  15,"&Consultar     F2","Muestra informacion sobre un campo",2);
  V->CreateMenu(MF_ENABLED,   6,"&Nuevo         F3","Muestra dialogo para introducir un nuevo campo",2);
  V->CreateMenu(MF_ENABLED,   7,"&Borrar        F4","Borra un campo existente de la memoria",2);
  V->CreateMenu(MF_SEPARATOR, 8,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,   9,"&Salir      Alt+X","Sale del programa",2);
  ////////// MENUS ACTUALIZA (10)
  V->CreateMenu(MF_ENABLED,  10,"&Actualiza","Actualiza los datos en las ventanas",1);
  V->CreateMenu(MF_ENABLED,  11,"&Memoria","Actualiza los datos en la ventana de memoria",2);
  V->CreateMenu(MF_ENABLED,  12,"&Pila","Actualiza los datos en la ventana de pila",2);
  V->CreateMenu(MF_ENABLED,  30,"&Estructura","Actualiza los datos en la ventana de la estructura",2);
  V->CreateMenu(MF_SEPARATOR,13,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  14,"&Todo      F7","Actualiza los datos en todas las ventanas",2);
  ////////// MENU DE VENTANA  (16-26)
  V->CreateMenu(MF_ENABLED,  16,"&Ventana","Abrir, mover y ajustar ventanas",1,RIGHT);
  V->CreateMenu(MF_GRAYED,   17,"&Tama¤o/Mover     Ctrl+F5","Cambia el tama¤o o la posicion de la ventana activa",2); /**/
  V->CreateMenu(MF_ENABLED,  18,"&Zoom                  F5","Maximiza o recupera el tama¤o de la ventana activa",2);
  V->CreateMenu(MF_GRAYED,   19,"&Cascada","Acomoda las ventanas del escritorio en cascada",2);
//  V->CreateMenu(MF_ENABLED,  19,"&Cascada","Acomoda las ventanas del escritorio en cascada",2);
  V->CreateMenu(MF_GRAYED,   20,"&Siguiente             F6","Activa la siguiente pantalla",2);
  V->CreateMenu(MF_ENABLED,  21,"Ce&rrar            Alt+F3","Cierra la ventana activa",2);
  V->CreateMenu(MF_ENABLED,  22,"Cerrar T&odas","Cierra todas las ventanas",2);
  V->CreateMenu(MF_SEPARATOR,23,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  24,"Estr&uctura","Abre la ventana con la estructura",2); /**/
  V->CreateMenu(MF_ENABLED,  25,"&Mensajes","Abre la ventana de mensajes",2);
  V->CreateMenu(MF_ENABLED,  26,"M&emoria","Abre la ventana del contenido de memoria",2); /**/
  V->CreateMenu(MF_ENABLED,  27,"&Pila","Abre la ventana del contenido de la pila",2);
  ////////// MENU DE AYUDA  empieza de derecha a izquierda
  V->CreateMenu(MF_ENABLED,  28,"A&yuda","Ayuda dentro de las funciones del programa",1, RIGHT); /**/
  V->CreateMenu(MF_ENABLED,  29,"&Acerca de...","Informacion sobre el programa",2); /**/
  //DIBUJA MENUS:
  V->PaintMenu();

  //ABRE VENTANAS:
  V->MenuAccion(27);
  V->MenuAccion(26);
  V->MenuAccion(25);
  V->MenuAccion(24);
  //CICLO DEL PROGRAMA:
    while(V->OnFly());
  //END CICLO DEL PROGRAMA
  delete V;

textcolor(LIGHTGRAY);
textbackground(BLACK);
clrscr();
  cout<<endl<<"Instituto Tecnol¢gico de Morelia";
  cout<<endl<<"  Tema 10: Campos est ticos en memoria.";
  cout<<endl<<"  Estructuras de Datos   Noviembre - 1998."<<endl;
  cout<<endl<<"  Equipo No. 14:";
  cout<<endl<<"   þ Germ n M‚ndez Bravo";
  cout<<endl<<"   þ Alfredo Gonz lez P‚rez";
  cout<<endl<<"   þ Julio C‚sar Aguirre Mor n"<<endl;
}

