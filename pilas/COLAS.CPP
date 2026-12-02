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
  V->CreateMenu(MF_ENABLED,   5,"Caja &1","Modificacion de los datos en la caja 1",1);
  V->CreateMenu(MF_ENABLED,   6,"Nivel &1","Inserta un elemento con prioridad 1 en la caja 1",2);
  V->CreateMenu(MF_ENABLED,   7,"Nivel &2","Inserta un elemento con prioridad 2 en la caja 1",2);
  V->CreateMenu(MF_ENABLED,   8,"Nivel &3","Inserta un elemento con prioridad 3 en la caja 1",2);
  V->CreateMenu(MF_SEPARATOR,11,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  12,"&Extraer","Borra el elemento con prioridad mas alta en la caja 1",2);
  V->CreateMenu(MF_ENABLED,  60,"&Vacia","Borra todos los elementos en la caja 1",2);

  V->CreateMenu(MF_ENABLED,  13,"Caja &2","Modificacion de los datos en la caja 2",1);
  V->CreateMenu(MF_ENABLED,  14,"Nivel &1","Inserta un elemento con prioridad 1 en la caja 2",2);
  V->CreateMenu(MF_ENABLED,  15,"Nivel &2","Inserta un elemento con prioridad 2 en la caja 2",2);
  V->CreateMenu(MF_ENABLED,  31,"Nivel &3","Inserta un elemento con prioridad 3 en la caja 2",2);
  V->CreateMenu(MF_SEPARATOR,51,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  32,"&Extraer","Borra el elemento con prioridad mas alta en la caja 2",2);
  V->CreateMenu(MF_ENABLED,  61,"&Vacia","Borra todos los elementos en la caja 2",2);

  V->CreateMenu(MF_ENABLED,  33,"Caja &3","Modificacion de los datos en la caja 3",1);
  V->CreateMenu(MF_ENABLED,  34,"Nivel &1","Inserta un elemento con prioridad 1 en la caja 3",2);
  V->CreateMenu(MF_ENABLED,  35,"Nivel &2","Inserta un elemento con prioridad 2 en la caja 3",2);
  V->CreateMenu(MF_ENABLED,  36,"Nivel &3","Inserta un elemento con prioridad 3 en la caja 3",2);
  V->CreateMenu(MF_SEPARATOR,37,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  38,"&Extraer","Borra el elemento con prioridad mas alta en la caja 3",2);
  V->CreateMenu(MF_ENABLED,  62,"&Vacia","Borra todos los elementos en la caja 3",2);

  V->CreateMenu(MF_ENABLED,  39,"Caja &4","Modificacion de los datos en la caja 4",1);
  V->CreateMenu(MF_ENABLED,  40,"Nivel &1","Inserta un elemento con prioridad 1 en la caja 4",2);
  V->CreateMenu(MF_ENABLED,  41,"Nivel &2","Inserta un elemento con prioridad 2 en la caja 4",2);
  V->CreateMenu(MF_ENABLED,  42,"Nivel &3","Inserta un elemento con prioridad 3 en la caja 4",2);
  V->CreateMenu(MF_SEPARATOR,43,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  44,"&Extraer","Borra el elemento con prioridad mas alta en la caja 4",2);
  V->CreateMenu(MF_ENABLED,  63,"&Vacia","Borra todos los elementos en la caja 4",2);

  V->CreateMenu(MF_ENABLED,  45,"Caja &5","Modificacion de los datos en la caja 5",1);
  V->CreateMenu(MF_ENABLED,  46,"Nivel &1","Inserta un elemento con prioridad 1 en la caja 5",2);
  V->CreateMenu(MF_ENABLED,  47,"Nivel &2","Inserta un elemento con prioridad 2 en la caja 5",2);
  V->CreateMenu(MF_ENABLED,  48,"Nivel &3","Inserta un elemento con prioridad 3 en la caja 5",2);
  V->CreateMenu(MF_SEPARATOR,49,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  50,"&Extraer","Borra el elemento con prioridad mas alta en la caja 5",2);
  V->CreateMenu(MF_ENABLED,  64,"&Vacia","Borra todos los elementos en la caja 5",2);

  V->CreateMenu(MF_ENABLED,  52,"&Aleatorio","Insercion de elementos aleatorios",1);
  V->CreateMenu(MF_ENABLED,  53,"&1 Elemento","Inserta un elemento aleatorio",2);
  V->CreateMenu(MF_ENABLED,  54,"&5 Elementos","Inserta 5 elementos aleatorios",2);
  V->CreateMenu(MF_ENABLED,  55,"1&0 Elementos","Inserta 10 elementos aleatorios",2);
  V->CreateMenu(MF_ENABLED,  56,"&20 Elementos","Inserta 20 elementos aleatorios",2);
  V->CreateMenu(MF_SEPARATOR,57,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  65,"&Vacia Todo","Borra todos los elementos en todas las cajas",2);

  ////////// MENUS ACTUALIZA (10)
//  V->CreateMenu(MF_ENABLED,  10,"&Actualiza","Actualiza los datos en las ventanas",1);
//  V->CreateMenu(MF_ENABLED,  30,"&Cajas","Actualiza los datos en la ventana de las cajas",2);

  V->CreateMenu(MF_ENABLED,  16,"&Ventana","Abrir, mover y ajustar ventanas",1,RIGHT);
  V->CreateMenu(MF_GRAYED,   17,"&Tama¤o/Mover     Ctrl+F5","Cambia el tama¤o o la posicion de la ventana activa",2); /**/
  V->CreateMenu(MF_ENABLED,  18,"&Zoom                  F5","Maximiza o recupera el tama¤o de la ventana activa",2);
  V->CreateMenu(MF_GRAYED,   19,"&Cascada","Acomoda las ventanas del escritorio en cascada",2);
  V->CreateMenu(MF_GRAYED,   20,"&Siguiente             F6","Activa la siguiente pantalla",2);
  V->CreateMenu(MF_ENABLED,  21,"Ce&rrar            Alt+F3","Cierra la ventana activa",2);
  V->CreateMenu(MF_ENABLED,  22,"Cerrar T&odas","Cierra todas las ventanas",2);
  V->CreateMenu(MF_SEPARATOR,23,"       ","        ",2);
  V->CreateMenu(MF_ENABLED,  24,"C&ajas","Abre la ventana con las cajas",2); /**/
  V->CreateMenu(MF_ENABLED,  25,"&Mensajes","Abre la ventana de mensajes",2);
//  V->CreateMenu(MF_ENABLED,  26,"M&emoria","Abre la ventana del contenido de memoria",2); /**/
//  V->CreateMenu(MF_ENABLED,  27,"&Pila","Abre la ventana del contenido de la pila",2);
  ////////// MENU DE AYUDA  empieza de derecha a izquierda
  V->CreateMenu(MF_ENABLED,  28,"A&yuda","Ayuda dentro de las funciones del programa",1, RIGHT); /**/
  V->CreateMenu(MF_ENABLED,  29,"&Acerca de...","Informacion sobre el programa",2); /**/
  //DIBUJA MENUS:
  V->PaintMenu();

  //ABRE VENTANAS:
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
  cout<<endl<<"  Colas por prioridad.";
  cout<<endl<<"  Estructuras de Datos   Noviembre - 1998."<<endl;
  cout<<endl<<"  Equipo No. 14:";
  cout<<endl<<"   þ Germ n M‚ndez Bravo";
  cout<<endl<<"   þ Alfredo Gonz lez P‚rez";
  cout<<endl<<"   þ Julio C‚sar Aguirre Mor n"<<endl;
}

