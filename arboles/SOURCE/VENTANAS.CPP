#include "ventanas.h"
#include <iostream.h>
#include <stdlib.h>
#include <conio.h>
#include <alloc.h>
#include <string.h>

int pila[MAXMEM];
int tope;
int registro=1;

tree::TREEPTR tree::busca(int numero) {
  return(busca(raiz,numero));
}
int lista::busca(int numero)
{
  if(actual==0) return NULL;
  LISTPTR aux=actual->right;
  while(aux!=actual) {
    if(aux->numero==numero) return TRUE;
    aux=aux->right;
  }
  if(aux->numero==numero) return TRUE;
  return FALSE;
}
tree::TREEPTR tree::busca(TREEPTR tree, int numero)
{
  if(tree==0) return NULL;
  if(tree->facturas.busca(numero))
    return tree;
  tree::TREEPTR p=busca(tree->left,numero);
  if(!p)  return busca(tree->right,numero);
  return p;
}

tree::TREEPTR tree::insert(char *nombre, char *addr)
{
  TREEPTR p=raiz;
  TREEPTR fp=NULL;
  TREEPTR q;
  while(p) {
    if(strcmp(nombre,p->nombre)==0) return p;
    q=(strcmp(nombre,p->nombre)<0) ? p->left : p->right;
    fp=p;
    p=q;
  }
  if(addr==0) return 0;
  q=maketree(nombre, addr);
  if(!fp) {
    raiz=q;
    return q;
  }
  (strcmp(nombre,fp->nombre)<0) ? fp->left=q : fp->right=q;
  return q;
}
int lista::insert(char *dato1, char *dato2, unsigned long dato3, int dato4, struct date *fecha)
{
  if(actual==NULL) {
    actual=new nodo;
    if(actual) {
      actual->left=actual;
      actual->right=actual;
    }
  }
  else {
    LISTPTR aux;
    aux=new nodo;
    if(aux) {
      aux->right=actual->right;
      aux->left=actual;
      actual->right=aux;
      aux->right->left=aux;
      actual=aux;
    }
  }
  if(actual) {
    actual->numero=registro++;
    strcpy(actual->dato1,dato1);
    strcpy(actual->dato2,dato2);
    actual->dato3=dato3;
    actual->dato4=dato4;
    actual->fecha.da_year=fecha->da_year;
    actual->fecha.da_day=fecha->da_day;
    actual->fecha.da_mon=fecha->da_mon;
    return TRUE;
  }
  return FALSE;
}
void lista::muestra(int numero, unsigned char far *Contenido)
{
  LISTPTR aux=actual->right;
  while(aux!=actual) {
    if(aux->numero==numero) break;
    aux=aux->right;
  }
  if(aux->numero==numero) {
    char nums[20];
    itoa(aux->fecha.da_day,nums,10);
    if(aux->fecha.da_day<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
    }
    print(50,2,"Fecha:   /  /",BLACK,LIGHTGRAY,Contenido);
    print(57,2,nums,BLACK,LIGHTGRAY,Contenido);
    itoa(aux->fecha.da_mon,nums,10);
    if(aux->fecha.da_mon<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
     }
     print(60,2,nums,BLACK,LIGHTGRAY,Contenido);
     itoa(aux->fecha.da_year,nums,10);
     print(63,2,nums,BLACK,LIGHTGRAY,Contenido);
     ultoa(aux->dato3*aux->dato4,nums,10);
     int lll=strlen(nums);
     nums[lll+1]=0;
     nums[lll]=nums[lll-1];
     nums[lll-1]=nums[lll-2];
     nums[lll-2]='.';
     print(54,19,nums,RED,LIGHTGRAY,Contenido);
     print(58,7,nums,BLUE,LIGHTGRAY,Contenido);
     itoa(aux->dato4,nums,10);
     print(2,7,nums,BLUE,LIGHTGRAY,Contenido);
     print(7,7,aux->dato1,BLUE,LIGHTGRAY,Contenido);
     print(17,7,aux->dato2,BLUE,LIGHTGRAY,Contenido);
     ultoa(aux->dato3,nums,10);
     nums[lll+1]=0;
     nums[lll]=nums[lll-1];
     nums[lll-1]=nums[lll-2];
     nums[lll-2]='.';
     print(48,7,nums,BLUE,LIGHTGRAY,Contenido);
  }
}
int lista::remove(int numero)
{
  if(actual==NULL) return FALSE;
  LISTPTR aux=actual->right;
  while(aux!=actual) {
    if(aux->numero==numero) break;
    aux=aux->right;
  }
  if(aux->numero==numero) {
    aux->left->right=aux->right;
    aux->right->left=aux->left;
    if(actual==aux) actual=aux->right;
    if(actual==aux) actual=NULL;
    delete aux;
  }
  else return FALSE;
  return TRUE;
}
int tree::cuenta(TREEPTR tree)
{
  return(tree->facturas.cuenta());
}
void tree::show(unsigned char far *Contenido)
{
  for(y=1;y<=25;y++)
    for(int x=1;x<=80;x++)
      print(x,y,' ',WHITE,BLUE,Contenido);
  y=1;
  print(1,y,"Nombre",WHITE,BLUE,Contenido);
  print(30,y," |                  ",LIGHTGRAY,BLUE,Contenido);
  print(33,y,"Numero",WHITE,BLUE,Contenido);
  print(40,y," |                  ",LIGHTGRAY,BLUE,Contenido);
  print(43,y,"Direccion",WHITE,BLUE,Contenido);
  print(67,y," |                  ",LIGHTGRAY,BLUE,Contenido);
  print(70,y++,"Facturas",WHITE,BLUE,Contenido);
  print(1,y++,"------------------------------+---------+--------------------------+---------",LIGHTGRAY,BLUE,Contenido);
  orden(raiz, Contenido);
  if(y==3) {
    for(int x=0;x<80;x++)
      print(1+x,y-1,'-',LIGHTGRAY,BLUE,Contenido);
    print(1,y,"Arbol vacio",WHITE,BLUE,Contenido);
  }
}
int tree::orden(TREEPTR tree, unsigned char far *Contenido)
{
  if(!tree) return 0;
  orden(tree->left, Contenido);
  print(1,y,"                             ",WHITE,BLUE,Contenido);
  print(1,y,tree->nombre,YELLOW,BLUE,Contenido);
  if(strlen(tree->nombre)>30)
    print(27,y,"...",YELLOW,BLUE,Contenido);
  print(30,y," |        ",LIGHTGRAY,BLUE,Contenido);
  char nums[20];
  itoa(tree->numero,nums,10);
  print(33,y,nums,LIGHTCYAN,BLUE,Contenido);
  print(40,y," |                            ",LIGHTGRAY,BLUE,Contenido);
  print(43,y,tree->addr,LIGHTCYAN,BLUE,Contenido);
  if(strlen(tree->addr)>24)
    print(64,y,"...",LIGHTCYAN,BLUE,Contenido);
  print(67,y," |                  ",LIGHTGRAY,BLUE,Contenido);
  int n=cuenta(tree);
  char nof[20];
  itoa(n,nof,10);
  print(70,y++,nof,WHITE,BLUE,Contenido);
  orden(tree->right, Contenido);
  return 1;
}
void tree::show_facturas( unsigned char far *Contenido)
{
  for(y=1;y<=25;y++)
    for(int x=1;x<=80;x++)
      print(x,y,' ',WHITE,BLUE,Contenido);
  y=1;
  print(1,y,"       |         |                              |            |     |",LIGHTGRAY,BLUE,Contenido);
  print(1,y,"Numero",WHITE,BLUE,Contenido);
  print(10,y,"Codigo",WHITE,BLUE,Contenido);
  print(20,y,"Descripcion",WHITE,BLUE,Contenido);
  print(51,y,"Fecha",WHITE,BLUE,Contenido);
  print(63,y,"Cant.",WHITE,BLUE,Contenido);
  print(70,y++,"Total",WHITE,BLUE,Contenido);
  for(int x=0;x<80;x++)
    print(1+x,y,'-',LIGHTGRAY,BLUE,Contenido);
  orden2(raiz, Contenido);
  if(y==2) print(1,y+1,"No hay facturas",WHITE,BLUE,Contenido);
}
int tree::orden2(TREEPTR tree, unsigned char far *Contenido)
{
  if(!tree) return 0;
  orden2(tree->left, Contenido);
  if(tree->facturas.cuenta()) {
    print(1,y,"-------+---------+------------------------------+------------+-----+----------",LIGHTGRAY,BLUE,Contenido);
    print(2,y++,tree->nombre,LIGHTGRAY,BLUE,Contenido);
  }
  y=tree->facturas.show(y, Contenido);
  orden2(tree->right, Contenido);
  return 1;
}
int lista::cuenta()
{
  if(actual==NULL) return 0;
  int c=1;
  LISTPTR aux=actual->right;
  while(aux!=actual) {
    c++;
    aux=aux->right;
  }
  return c;
}
int lista::showB(int y, unsigned char far *Contenido)
{
  if(actual==NULL) return y;
  LISTPTR aux=actual->right;
  char nums[20];
  char nums2[20];
  int x=0;
  while(aux!=actual) {
    /* cambio y encontrar el total */
    ultoa(aux->dato3*aux->dato4,nums2,10);
    int lll=strlen(nums2);
    nums2[lll+1]=0;
    nums2[lll]=nums2[lll-1];
    nums2[lll-1]=nums2[lll-2];
    nums2[lll-2]='.';
    /****************/
    print(x+1,y,"       |         |            |",LIGHTGRAY,BLUE,Contenido);
    if(x>0) print(40,y,'³',LIGHTGRAY,BLUE,Contenido);
    itoa(aux->numero,nums,10);
    print(x+1,y,nums,YELLOW,BLUE,Contenido);
    print(x+10,y,aux->dato1,YELLOW,BLUE,Contenido);
    print(x+22,y,"/  /",WHITE,BLUE,Contenido);
    itoa(aux->fecha.da_day,nums,10);
    if(aux->fecha.da_mon<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
    }
    print(x+20,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_mon,nums,10);
    if(aux->fecha.da_mon<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
    }
    print(x+23,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_year,nums,10);
    print(x+26,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->dato4,nums,10);
    print(x+33,y++,nums2,LIGHTRED,BLUE,Contenido);
    if(y>21) {
      x+=40;
      y=1;
    }
    aux=aux->right;
  }
    /* cambio y encontrar el total */
    ultoa(aux->dato3*aux->dato4,nums2,10);
    int lll=strlen(nums2);
    nums2[lll+1]=0;
    nums2[lll]=nums2[lll-1];
    nums2[lll-1]=nums2[lll-2];
    nums2[lll-2]='.';
    /****************/
    print(x+1,y,"       |         |            |",LIGHTGRAY,BLUE,Contenido);
    if(x>0) print(40,y,'³',LIGHTGRAY,BLUE,Contenido);
    itoa(aux->numero,nums,10);
    print(x+1,y,nums,YELLOW,BLUE,Contenido);
    print(x+10,y,aux->dato1,YELLOW,BLUE,Contenido);
    print(x+22,y,"/  /",WHITE,BLUE,Contenido);
    itoa(aux->fecha.da_day,nums,10);
    if(aux->fecha.da_mon<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
    }
    print(x+20,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_mon,nums,10);
    if(aux->fecha.da_mon<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
    }
    print(x+23,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_year,nums,10);
    print(x+26,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->dato4,nums,10);
    print(x+33,y++,nums2,LIGHTRED,BLUE,Contenido);
    if(y>21) {
      x+=40;
      y=1;
    }
  return y;
}
int lista::show(int y, unsigned char far *Contenido)
{
  if(actual==NULL) return y;
  LISTPTR aux=actual->right;
  char nums[20];
  char nums2[20];
  while(aux!=actual) {
    /* cambio y encontrar el total */
    ultoa(aux->dato3*aux->dato4,nums2,10);
    int lll=strlen(nums2);
    nums2[lll+1]=0;
    nums2[lll]=nums2[lll-1];
    nums2[lll-1]=nums2[lll-2];
    nums2[lll-2]='.';
    /****************/
    print(1,y,"       |         |                              |            |     |",LIGHTGRAY,BLUE,Contenido);
    itoa(aux->numero,nums,10);
    print(1,y,nums,YELLOW,BLUE,Contenido);
    print(10,y,aux->dato1,YELLOW,BLUE,Contenido);
    print(20,y,aux->dato2,YELLOW,BLUE,Contenido);
    print(53,y,"/  /",WHITE,BLUE,Contenido);
    itoa(aux->fecha.da_day,nums,10);
    if(aux->fecha.da_mon<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
    }
    print(51,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_mon,nums,10);
    if(aux->fecha.da_mon<10) {
      nums[1]=nums[0];
      nums[0]='0';
      nums[2]=0;
    }
    print(54,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_year,nums,10);
    print(57,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->dato4,nums,10);
    print(64,y,nums,YELLOW,BLUE,Contenido);
    print(70,y++,nums2,LIGHTRED,BLUE,Contenido);
    aux=aux->right;
  }
    /* cambio y encontrar el total */
    ultoa(aux->dato3*aux->dato4,nums2,10);
    int lll=strlen(nums2);
    nums2[lll+1]=0;
    nums2[lll]=nums2[lll-1];
    nums2[lll-1]=nums2[lll-2];
    nums2[lll-2]='.';
    /****************/
    print(1,y,"       |         |                              |            |     |",LIGHTGRAY,BLUE,Contenido);
    itoa(aux->numero,nums,10);
    print(1,y,nums,YELLOW,BLUE,Contenido);
    print(10,y,aux->dato1,YELLOW,BLUE,Contenido);
    print(20,y,aux->dato2,YELLOW,BLUE,Contenido);
    print(53,y,"/  /",WHITE,BLUE,Contenido);
    itoa(aux->fecha.da_day,nums,10);
    print(51,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_mon,nums,10);
    print(54,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->fecha.da_year,nums,10);
    print(57,y,nums,LIGHTCYAN,BLUE,Contenido);
    itoa(aux->dato4,nums,10);
    print(64,y,nums,YELLOW,BLUE,Contenido);
    print(70,y++,nums2,LIGHTRED,BLUE,Contenido);
  return y;
}
void printb(int x, int y, char *str, int fc, int bc,
           unsigned char far *screen, int press) {
    char *sName=str;
    int FC=fc;
    while(*sName) {
      if(*sName=='&') {
        if(press==FALSE) FC=RED;
      }
      else {
        print(x++, y, sName, FC, bc, screen);
        if(*sName!='&') FC=fc;
      }
      sName++;
    }
}
void button(int press,int x,int y,char *caption, int col=0,
     unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0))
{
  int color = BLACK;
  MouseHide();
  if(press) {
    press=1;
    color=WHITE;
  }
  int FIRST, SECOND;
  if(col==0) {
    FIRST=GREEN;
    SECOND=LIGHTGRAY;
  }
  if(col==1) {
    FIRST=LIGHTGRAY;
    SECOND=RED;
  }
  if(col==2) {
    FIRST=GREEN;
    SECOND=BLUE;
  }
  print(press+x,y,' ',color,FIRST,screen);
  printb(press+x+1,y,caption,color,FIRST,screen, press);
  print(press+x+1+strlen(caption),y,' ',color,FIRST,screen);
  if(press==FALSE) {
    print(x+strlen(caption)+2,y,'Ü',BLACK,SECOND,screen);
    for(int qx=0;qx<strlen(caption)+2;qx++)
      print(qx+x+1,y+1,'ß',BLACK,SECOND,screen);
  }
  else {
    print(x,y,' ',BLACK,SECOND,screen);
    for(int qx=0;qx<strlen(caption)+2;qx++)
      print(qx+x+1,y+1,' ',BLACK,SECOND,screen);
  }
  MouseShow();
}
void waitretrace() {
asm mov dx, 0x3da
l1:
asm {
 in al, dx
 and al, 0x08
 jnz l1
}
l2:
asm {
 in al, dx
 and al, 0x08
 jz l2
}
}
int CDesk::ask_info(char *caption, char *title, char *title2, char *Q1, char *A1, char *Q2, char *A2, char *Q3, unsigned long *A3, char *Q4, int *A4, struct date *fecha)
{
    for(int iXX=10;iXX<=80;iXX++)
      print(iXX,25,' ', MenuBase->GetFGColor(), MenuBase->GetBGColor());
    struct date d;
    struct time t;
    getdate(&d);
    char time[20];
    char oldtime[20];
    struct linea {
      char *dato;
      int tipo;
      int maxlen;
      int linea;
      int largo;
      int x,y;
    };
    int SUM=0;
    if(Q3) SUM=3;
    if(Q4)SUM+=2;
    MouseHide();
    Create(caption,WS_DLGFRAME+WS_CAPTION+WS_SHADOWED+WS_WHITE,50,20,5-(SUM>>1),46,14+SUM);
    print(2,2,title,BLACK,LIGHTGRAY,WndActiva->Contenido);
    print(2,3,title2,BLACK,LIGHTGRAY,WndActiva->Contenido);

    print(2,5,Q1,BLACK,LIGHTGRAY,WndActiva->Contenido);
    print(2,6,"                                          ",WHITE,BLUE,WndActiva->Contenido);
    print(3,6,A1,LIGHTGRAY,BLUE,WndActiva->Contenido);
    if(Q2) {
      print(2,8,Q2,BLACK,LIGHTGRAY,WndActiva->Contenido);
      print(2,9,"                                          ",WHITE,BLUE,WndActiva->Contenido);
      print(3,9,A2,LIGHTGRAY,BLUE,WndActiva->Contenido);
    }
    if(Q3) {
      print(2,11,Q3,BLACK,LIGHTGRAY,WndActiva->Contenido);
      print(2,12,"                            ",WHITE,BLUE,WndActiva->Contenido);
      print(3,12,'$',LIGHTGRAY,BLUE,WndActiva->Contenido);
      char nums[20];
      ultoa(*A3,nums,10);
      if(*A3!=0) print(3,12,nums,LIGHTGRAY,BLUE,WndActiva->Contenido);
    }
    if(Q4) {
      print(31,11,Q4,BLACK,LIGHTGRAY,WndActiva->Contenido);
      print(31,12,"             ",WHITE,BLUE,WndActiva->Contenido);
      char nums[20];
      itoa(*A4,nums,10);
      if(*A4!=0) print(32,12,nums,LIGHTGRAY,BLUE,WndActiva->Contenido);
      print(3,14,"Total: ",BLACK,LIGHTGRAY,WndActiva->Contenido);
      print(10,14," $ 0.00           ",CYAN,BLUE,WndActiva->Contenido);
      itoa(d.da_day,nums,10);
      if(d.da_day<10) {
        nums[1]=nums[0];
        nums[0]='0';
        nums[2]=0;
      }
      print(26,1,"Fecha:   /  /",BLACK,LIGHTGRAY,WndActiva->Contenido);
      print(33,1,nums,BLACK,LIGHTGRAY,WndActiva->Contenido);
      itoa(d.da_mon,nums,10);
      if(d.da_mon<10) {
        nums[1]=nums[0];
        nums[0]='0';
        nums[2]=0;
      }
      print(36,1,nums,BLACK,LIGHTGRAY,WndActiva->Contenido);
      itoa(d.da_year,nums,10);
      print(39,1,nums,BLACK,LIGHTGRAY,WndActiva->Contenido);
    }

    button(0,10,11+SUM,"&Aceptar",0,WndActiva->Contenido);
    button(0,26,11+SUM,"&Cancelar",0,WndActiva->Contenido);
    MouseHide();
    WndActiva->PaintWindow();
    MouseShow();
    char iA1[41];
    char iA2[41];
    char iA3[30];
    char iA4[20];
    iA1[0]=0;
    iA2[0]=0;
    iA3[0]=0;
    iA4[0]=0;
    strcpy(iA1,A1);
    if(Q2) strcpy(iA2,A2);
    if(Q3) {
      if(*A3!=0) ultoa(*A3,iA3,10);
    }
    if(Q4) {
      if(*A4!=0) itoa(*A4,iA4,10);
    }
     linea uno;
     linea dos;
     linea tres;
     linea cuatro;
     uno.maxlen=40;
     uno.tipo=0;
     uno.linea=1;
     uno.dato=iA1;
     uno.largo=strlen(iA1);
     uno.x=3+uno.largo;
     uno.y=6;
     if(Q2) {
       dos.maxlen=40;
       dos.tipo=0;
       dos.linea=2;
       dos.dato=iA2;
       dos.largo=strlen(iA2);
       dos.x=3+dos.largo;
       dos.y=9;
     }
     if(Q3) {
       tres.maxlen=24;
       tres.tipo=1;
       tres.linea=3;
       tres.dato=iA3;
       tres.largo=strlen(iA3);
       tres.x=5+tres.largo;
       tres.y=12;
     }
     if(Q4) {
       cuatro.maxlen=11;
       cuatro.tipo=1;
       cuatro.linea=4;
       cuatro.dato=iA4;
       cuatro.largo=strlen(iA4);
       cuatro.x=32+cuatro.largo;
       cuatro.y=12;
     }
    linea *actual=0;
    char m;
    int nop, moving=FALSE;
    int OK=FALSE;
    int dentro=TRUE;
    int AnchoOld, AltoOld;
    int Accion;
    int FPRESS=TRUE;
    int XDif, YDif;
    int boton=0;
    if(Q4&&(!(*iA4))) actual=&cuatro;
    if(Q3&&(!(*iA3))) actual=&tres;
    if(Q2&&(!(*iA2))) actual=&dos;
    if(Q1&&(!(*iA1))) actual=&uno;
    if(!actual) actual=&uno;
    print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,WHITE,BLUE);
    gotoxy(WndActiva->iX+actual->x,WndActiva->iY+actual->y);
    while(dentro) {
      MouseActualiza();
      char nums[20];
      gettime(&t);
      time[0]=0;
      if(t.ti_hour<10) strcat(time," ");
      itoa(t.ti_hour,time,10);
      strcat(time,":");
      if(t.ti_min<10) strcat(time,"0");
      itoa(t.ti_min,nums,10);
      strcat(time,nums);
      strcat(time,":");
      if(t.ti_sec<10) strcat(time,"0");
      itoa(t.ti_sec,nums,10);
      strcat(time,nums);
      if(strcmp(oldtime,time)) {
        strcpy(oldtime,time);
        if(MouseY==25&&MouseX<=9) MouseHide();
        print(2,25,time,BLACK, LIGHTGRAY);
        MouseShow();
      }
      if(LB) {
        if(FPRESS) {
          FPRESS=FALSE;
          gotoxy(1,1);
          MouseHide();
          print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,LIGHTGRAY,BLUE);
          MouseShow();
          Accion=WndActiva->IsHere(MouseX,MouseY);
          if(Accion==IH_TOCLOSE) dentro=FALSE;
          if(Accion==IH_TOMOVE) {
            WndActiva->BM(TRUE);
            moving=TRUE;
            XDif=MouseX-WndActiva->iX;
            YDif=MouseY-WndActiva->iY;
          }
        }
        if(moving==FALSE) {
          if(MouseX>=WndActiva->iX+uno.x-1&&MouseX<=WndActiva->iX+uno.x+uno.maxlen+1)
            if(MouseY==WndActiva->iY+uno.y) actual=&uno;
          if(MouseX>=WndActiva->iX+dos.x-1&&MouseX<=WndActiva->iX+dos.x+dos.maxlen+1)
            if(Q2&&MouseY==WndActiva->iY+dos.y) actual=&dos;
          if(MouseX>=WndActiva->iX+tres.x-3&&MouseX<=WndActiva->iX+tres.x+tres.maxlen)
            if(Q3&&MouseY==WndActiva->iY+tres.y) actual=&tres;
          if(MouseX>=WndActiva->iX+cuatro.x-1&&MouseX<=WndActiva->iX+cuatro.x+cuatro.maxlen+1)
            if(Q4&&MouseY==WndActiva->iY+cuatro.y) actual=&cuatro;
          if(MouseY==WndActiva->iY+11+SUM) {
            if(MouseX>=WndActiva->iX+10&&MouseX<=WndActiva->iX+18) {
              if(boton!=1) {
                button(1,WndActiva->iX+10,WndActiva->iY+11+SUM,"&Aceptar");
                boton=1;
              }
            }
            else {
              if(boton==1) {
                button(0,WndActiva->iX+10,WndActiva->iY+11+SUM,"&Aceptar");
                boton=0;
              }
            }
            if(MouseX>=WndActiva->iX+26&&MouseX<=WndActiva->iX+35) {
              if(boton!=2) {
                button(1,WndActiva->iX+26,WndActiva->iY+11+SUM,"&Cancelar");
                boton=2;
              }
            }
            else {
              if(boton==2) {
                button(0,WndActiva->iX+26,WndActiva->iY+11+SUM,"&Cancelar");
                boton=0;
              }
            }
          }
          else {
            if(boton==1)
              button(0,WndActiva->iX+10,WndActiva->iY+11+SUM,"&Aceptar");
            if(boton==2)
              button(0,WndActiva->iX+26,WndActiva->iY+11+SUM,"&Cancelar");
            boton=0;
          }
        }
        if(Accion==IH_TOMOVE) {
          AnchoOld=WndActiva->iAncho;
          AltoOld=WndActiva->iAlto;
          if(MouseX-XDif-1>MAX_X-AnchoOld) MouseX=MAX_X-AnchoOld+XDif+1;
          if(MouseY-YDif-1>MAX_Y-AltoOld) MouseY=MAX_Y-AltoOld+YDif+1;
          WndActiva->MoveWindow(MouseX-XDif,MouseY-YDif);
        }
      }
      else {
        if(FPRESS==FALSE) {
          gotoxy(actual->x+WndActiva->iX,actual->y+WndActiva->iY);
          WndActiva->BM(FALSE);
          moving=FALSE;
          MouseHide();
          print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,WHITE,BLUE);
          MouseShow();
          if(boton==1) {
            button(0,WndActiva->iX+10,WndActiva->iY+11+SUM,"&Aceptar");
            nop=FALSE;
            if(Q4) if(cuatro.largo==0) nop=4;
            if(Q3) if(tres.largo==0) nop=3;
            if(Q2) if(dos.largo==0) nop=2;
            if(uno.largo==0) nop=1;
            if(!nop) OK=TRUE;
            if(nop) {
              MouseHide();
              print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,LIGHTGRAY,BLUE);
              if(nop==1) actual=&uno;
              if(nop==2) actual=&dos;
              if(nop==3) actual=&tres;
              if(nop==4) actual=&cuatro;
              print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,WHITE,BLUE);
              gotoxy(actual->x+WndActiva->iX,actual->y+WndActiva->iY);
              MouseShow();
              beep();
            }
          }
          if(boton==2)
            button(0,WndActiva->iX+26,WndActiva->iY+11+SUM,"&Cancelar");
          if(boton&&!nop) dentro=FALSE;
          if(boton==2) dentro=FALSE;
          boton=0;
        }
        FPRESS=TRUE;
        if(kbhit()) {
          if(Get_Control_Keys(ALT)) {
            while(kbhit()) m=getch();
            ungetch(m);
            if(m!=30&&m!=46) m=0;
            if(m==30) m=13;
            if(m==46) m=27;
          }
          else m=getch();
          switch(m) {
            case  0: getch();
                     break;
            case  9: MouseHide();
                     print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,LIGHTGRAY,BLUE);
                     int lin=actual->linea;
                     if(Q2)  if(lin==1) actual=&dos;
                     if(!Q2) if(lin==1) actual=&uno;
                     if(Q3)  if(lin==2) actual=&tres;
                     if(!Q3) if(lin==2) actual=&uno;
                     if(Q4)  if(lin==3) actual=&cuatro;
                     if(!Q4) if(lin==3) actual=&uno;
                     if(lin==4) actual=&uno;
                     print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,WHITE,BLUE);
                     gotoxy(actual->x+WndActiva->iX,actual->y+WndActiva->iY);
                     MouseShow();
                     break;
            case 13: nop=FALSE;
                     if(Q4) if(cuatro.largo==0) nop=4;
                     if(Q3) if(tres.largo==0) nop=3;
                     if(Q2) if(dos.largo==0) nop=2;
                     if(uno.largo==0) nop=1;
                     if(!nop) {
                       dentro=FALSE;
                       OK=TRUE;
                     }
                     else {
                       MouseHide();
                       print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,LIGHTGRAY,BLUE);
                       if(nop==1) actual=&uno;
                       if(nop==2) actual=&dos;
                       if(nop==3) actual=&tres;
                       if(nop==4) actual=&cuatro;
                       print(actual->x-actual->largo+WndActiva->iX,actual->y+WndActiva->iY,actual->dato,WHITE,BLUE);
                       gotoxy(actual->x+WndActiva->iX,actual->y+WndActiva->iY);
                       MouseShow();
                     }
                     break;
            case 27: dentro=FALSE;
                     break;
          }
          if(m==8) {
            if(actual->largo>0) {
              actual->largo--;
              actual->x--;
              actual->dato[actual->largo]=0;
              gotoxy(actual->x+WndActiva->iX,actual->y+WndActiva->iY);
              print(actual->x,actual->y,' ',LIGHTGRAY,BLUE,WndActiva->Contenido);
              MouseHide();
              print(actual->x+WndActiva->iX,actual->y+WndActiva->iY,' ',WHITE,BLUE);
              MouseShow();
            }
            else beep();
          }
          if(actual->tipo==1) if((m<48||m>57)&&m!=46) m=0;
          if(m>31) {
            if(actual->largo<actual->maxlen) {
              print(actual->x,actual->y,m,LIGHTGRAY,BLUE,WndActiva->Contenido);
              MouseHide();
              print(actual->x+WndActiva->iX,actual->y+WndActiva->iY,m,WHITE,BLUE);
              MouseShow();
              actual->dato[actual->largo++]=m;
              actual->dato[actual->largo]=0;
              actual->x++;
              gotoxy(actual->x+WndActiva->iX,actual->y+WndActiva->iY);
            }
            else beep();
          }
          if(Q4&&Q3) {
            char totnum[40];
            unsigned long total=(unsigned long)(atof(tres.dato)*100);
            total*=atol(cuatro.dato);
            if(total!=0) {
              ultoa(total,totnum,10);
              int larg=strlen(totnum);
              totnum[larg+1]=0;
              totnum[larg]=totnum[larg-1];
              totnum[larg-1]=totnum[larg-2];
              totnum[larg-2]='.';
            }
            else strcpy(totnum,"0.00");
            print(13,14,"               ",CYAN,BLUE,WndActiva->Contenido);
            print(13,14,totnum,CYAN,BLUE,WndActiva->Contenido);
            print(WndActiva->iX+13,WndActiva->iY+14,"               ",CYAN,BLUE);
            print(WndActiva->iX+13,WndActiva->iY+14,totnum,CYAN,BLUE);
          }
        }
      }
    }
    gotoxy(1,1);
    Destroy();
    MouseHide();
    for(iXX=10;iXX<=80;iXX++)
      print(iXX,25,' ', MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(13,25,"F1", RED, MenuBase->GetBGColor());
    print(16,25,"Ayuda", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(23,25,"F5", RED, MenuBase->GetBGColor());
    print(26,25,"Maximiza", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(36,25,"Alt-X", RED, MenuBase->GetBGColor());
    print(42,25,"Salir", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    MouseShow();
    if(OK==TRUE) {
      strcpy(A1,iA1);
      if(Q2) strcpy(A2,iA2);
      if(Q3) *A3=(unsigned long)(atof(tres.dato)*100);
      if(Q4) *A4=atoi(iA4);
      if(fecha) {
        fecha->da_year=d.da_year;
        fecha->da_day=d.da_day;
        fecha->da_mon=d.da_mon;
      }
    }
/*  cout<<endl<<endl<<A1;
  if(Q2) cout<<endl<<A2;
  if(Q3) cout<<endl<<*A3;  /**/
  return OK;
}
void CDesk::mensaje(char *caption, char *mensajeA, char *mensajeB=0)
{
   int SUM=0;
   char m;
   beep();
   if(mensajeB) SUM=1;
   MouseHide();
    for(int iXX=10;iXX<=80;iXX++)
      print(iXX,25,' ', MenuBase->GetFGColor(), MenuBase->GetBGColor());
   Create(caption,WS_BORDER+WS_CAPTION+WS_RED,50,20,7-SUM,40,7+SUM);
   print(20-(strlen(mensajeA)>>1)-1,2,mensajeA,YELLOW,RED,WndActiva->Contenido);
   if(mensajeB) print(20-(strlen(mensajeA)>>1)-1,3,mensajeB,YELLOW,RED,WndActiva->Contenido);
   button(0,14,4+SUM,"Aceptar",1,WndActiva->Contenido);
   MouseHide();
   WndActiva->PaintWindow();
   MouseShow();
   int dentro=TRUE;
   int FPRESS=TRUE;
   int XDif, YDif, AnchoOld, AltoOld;
   int Accion,moving=FALSE, boton=0;
   char time[20];
   char oldtime[20];
   struct time t;
   while(dentro) {
     MouseActualiza();
      char nums[20];
      gettime(&t);
      time[0]=0;
      if(t.ti_hour<10) strcat(time," ");
      itoa(t.ti_hour,time,10);
      strcat(time,":");
      if(t.ti_min<10) strcat(time,"0");
      itoa(t.ti_min,nums,10);
      strcat(time,nums);
      strcat(time,":");
      if(t.ti_sec<10) strcat(time,"0");
      itoa(t.ti_sec,nums,10);
      strcat(time,nums);
      if(strcmp(oldtime,time)) {
        strcpy(oldtime,time);
        if(MouseY==25&&MouseX<=9) MouseHide();
        print(2,25,time,BLACK, LIGHTGRAY);
        MouseShow();
      }
     if(LB) {
       if(FPRESS==TRUE) {
         FPRESS=FALSE;
         Accion=WndActiva->IsHere(MouseX,MouseY);
         if(Accion==IH_TOCLOSE) dentro=FALSE;
         if(Accion==IH_TOMOVE) {
           WndActiva->BM(TRUE);
           moving=TRUE;
           XDif=MouseX-WndActiva->iX;
           YDif=MouseY-WndActiva->iY;
         }
       }
       else {
         if(Accion==IH_TOMOVE) {
           AnchoOld=WndActiva->iAncho;
           AltoOld=WndActiva->iAlto;
           if(MouseX-XDif-1>MAX_X-AnchoOld) MouseX=MAX_X-AnchoOld+XDif+1;
           if(MouseY-YDif-1>MAX_Y-AltoOld) MouseY=MAX_Y-AltoOld+YDif+1;
           WndActiva->MoveWindow(MouseX-XDif,MouseY-YDif);
         }
         if(moving==FALSE) {
           if(MouseY==4+SUM+WndActiva->iY&&MouseX>=WndActiva->iX+15&&MouseX<=WndActiva->iX+23) {
             if(boton==0) {
               MouseHide();
               button(1,14+WndActiva->iX,4+SUM+WndActiva->iY,"Aceptar",1);
               MouseShow();
               boton=1;
             }
           }
           else {
             if(boton==1) {
               MouseHide();
               button(0,14+WndActiva->iX,4+SUM+WndActiva->iY,"Aceptar",1);
               MouseShow();
               boton=0;
             }
           }
         }
       }
     }
     else {
       if(FPRESS==FALSE) {
         FPRESS=TRUE;
         WndActiva->BM(FALSE);
         moving=FALSE;
         if(boton==1) dentro=FALSE;
       }
       if(kbhit()) {
         m=getch();
         if(m==0) getch();
         if(m==32||m==13||m==27) dentro=FALSE;
       }
     }
   }
   Destroy();
    MouseHide();
    for(iXX=10;iXX<=80;iXX++)
      print(iXX,25,' ', MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(13,25,"F1", RED, MenuBase->GetBGColor());
    print(16,25,"Ayuda", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(23,25,"F5", RED, MenuBase->GetBGColor());
    print(26,25,"Maximiza", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(36,25,"Alt-X", RED, MenuBase->GetBGColor());
    print(42,25,"Salir", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    MouseShow();
}
int CDesk::crea_cliente()
{
  char name[41];
  char address[41];
  char title[40];
  int cont=TRUE;
  address[0]=0;
  name[0]=0;
  strcpy(title,"Cliente numero: ");
  char nums[20];
  itoa(arbol.clientes,nums,10);
  strcat(title, nums);
  cont=ask_info("Crear un nuevo cliente...",
                title, "",
                "Nombre del cliente:",name,
                "Direccion del cliente:",address);
  if(cont) {
    tree::TREEPTR q=arbol.insert(name,0);
    if(q) {
      if(q) mensaje("AVISO!","Cliente ya existente.");
    }
    else {
      q=arbol.insert(name,address);
    }
  }
  return cont;
}
int CDesk::factura(char *nombre)
{
  int regresa=1;
  tree::TREEPTR q=arbol.insert(nombre,0);
  char name[41];
  char address[41];
  int cont=TRUE;
  address[0]=0;
  strcpy(name,nombre);
  char title[40];
  if(q) strcpy(address,q->addr);
  if(!q) {
    strcpy(title,"Creando cliente numero: ");
    char nums[20];
    itoa(arbol.clientes,nums,10);
    strcat(title, nums);
    cont=ask_info("Crear un nuevo cliente...",
                  "El cliente especificado no existe.",title,
                  "Nombre del cliente:",name,
                  "Direccion del cliente:",address);
    if(cont) {
      q=arbol.insert(name,0);
      if(q) mensaje("AVISO!","Cliente ya existente,","Omitiendo direccion.");
      else regresa=2;
    }
  }
  if(cont) {
    q=arbol.insert(name,address);
    if(q) {
      struct date fecha;
      char A[41], B[41];
      unsigned long C=0;
      int D=0;
      A[0]=0;
      B[0]=0;
      char title2[40];
      strcpy(title,"Cliente: ");
      strcat(title, q->nombre);
      strcpy(title2,"Factura Numero: ");
      char nums[20];
      itoa(registro,nums,10);
      strcat(title2, nums);
      cont=ask_info("Nueva factura...",
               title, title2,
               "Codigo:",A,
               "Descripcion:",B,
               "Precio unitario:", &C,
               "Cantidad:", &D, &fecha);
      if(cont) q->facturas.insert(A,B,C,D, &fecha);
    }
  }
  if(cont) return regresa;
  return 0;
}
tree::TREEPTR CDesk::pide_numero(char *cliente, int *nume)
{
  int cont;
  char nombre[41];
  char numero[41];
  int num=0;
  nombre[0]=0;
  numero[0]=0;
  cont=ask_info("Localizar factura...",
                "Deme el numero de factura que", "desea localizar.",
                "Numero de factura:",numero);
  if(cont) {
     num=atoi(numero);
     if(num) {
       tree::TREEPTR q;
       q=arbol.busca(num);
       if(q)  {
         strcpy(cliente,nombre);
         *nume=num;
         return q;
       }
       mensaje("ERROR!","Numero de factura no existente.");
       return 0;
     }
     else {
       mensaje("ERROR!","Numero de factura no valido.");
       return 0;
     }
  }
  return 0;
}
int CDesk::borrar_por_numero()
{
  char nombre[41];
  int numero;
  tree::TREEPTR q=pide_numero(nombre, &numero);
  if(q) {
    q->facturas.remove(numero);
    return TRUE;
  }
  return FALSE;
}
void Borde3D(int ix, int iy, int iancho, int ialto, unsigned char far *Contenido)
{
  for(int y=iy;y<iy+ialto;y++) {
    print(ix,y,'³',WHITE,LIGHTGRAY,Contenido);
    print(ix+iancho,y,'³',DARKGRAY,LIGHTGRAY,Contenido);
  }
  for(int x=ix;x<ix+iancho;x++) {
    print(x,iy,'Ä',WHITE,LIGHTGRAY,Contenido);
    print(x,iy+ialto,'Ä',DARKGRAY,LIGHTGRAY,Contenido);
  }
  print(ix,iy,'Ú',WHITE,LIGHTGRAY,Contenido);
  print(ix+iancho,iy,'¿',DARKGRAY,LIGHTGRAY,Contenido);
  print(ix,iy+ialto,'À',WHITE,LIGHTGRAY,Contenido);
  print(ix+iancho,iy+ialto,'Ù',DARKGRAY,LIGHTGRAY,Contenido);
}
void CDesk::buscar_por_numero()
{
  char nombre[41];
  int numero;
  tree::TREEPTR q=pide_numero(nombre, &numero);
  if(q) {
      MouseHide();
      Create("Factura de la empresa X",WS_CAPTION+WS_DLGFRAME+WS_GRAY,21,5,2,70,24);
      Borde3D(1,4,67,16,WndActiva->Contenido);
      for(int x=0;x<66;x++) {
        print(x+2,6,'Ä',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
        print(x+2,18,'Í',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      }
      for(x=0;x<11;x++)
        print(57,7+x,'³',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(57,6,'Â',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(57,18,'Ï',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      for(x=0;x<11;x++)
        print(47,7+x,'³',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(47,6,'Â',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(47,18,'Ï',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      for(x=0;x<11;x++)
        print(16,7+x,'³',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(16,6,'Â',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(16,18,'Ï',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      for(x=0;x<11;x++)
        print(6,7+x,'³',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(6,6,'Â',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(6,18,'Ï',DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(2,5,"Cant",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(9,5,"Clave",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(25,5,"Descripcion",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(51,5,"P.U.",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(59,5,"Importe",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(47,19,"Total:",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
      print(2,1,"Cliente:",BLACK,LIGHTGRAY,WndActiva->Contenido);
      print(3,2,q->nombre,RED,LIGHTGRAY,WndActiva->Contenido);
      print(44,1,"Factura No.:",BLACK,LIGHTGRAY,WndActiva->Contenido);
      char nums[20];
      itoa(q->numero,nums,10);
      print(57,1,nums,BLACK,LIGHTGRAY,WndActiva->Contenido);
      print(3,3,q->addr,RED,LIGHTGRAY,WndActiva->Contenido);
      q->facturas.muestra(numero,WndActiva->Contenido);
      WndActiva->PaintWindow();
      MouseShow();
  }
}
void CDesk::borrar_por_cliente()
{
  char nombre[41];
  tree::TREEPTR q=buscar_cliente(nombre);
  if(q) {
    char nams[40];
    if(q->facturas.cuenta()) {
      strcpy(nams,"Facturas de: ");
      strcat(nams,nombre);
      MouseHide();
      Create(nams,WS_STANDAR-WS_WINDOWID,20,1,2,80,24);
/*      Borde3D(6,1,24,6,WndActiva->Contenido);
      print(8,2,"No. de factura:",LIGHTCYAN,BLUE,WndActiva->Contenido);
      print(8,3,"                ",WHITE,CYAN,WndActiva->Contenido);
      button(0,8,5,"&Borrar",2,WndActiva->Contenido);
      button(0,18,5,"&Cancelar",2,WndActiva->Contenido);*/
      q->facturas.showB(1,WndActiva->Contenido); //8
      WndActiva->PaintWindow();
      MouseShow();
    }
    else mensaje("AVISO!","No existen facturas del","cliente especificado.");
  }
}
void CDesk::buscar_por_cliente()
{
  char nombre[41];
  if(buscar_cliente(nombre)) {
  }
}
int CDesk::consulta_cliente()
{
  char nombre[41];
  char address[41];
  char title[41];
  int cont=FALSE;
  tree::TREEPTR q=buscar_cliente(nombre);
  if(q) {
    strcpy(title,"Modificando cliente numero: ");
    char nums[20];
    itoa(q->numero,nums,10);
    strcat(title, nums);
    strcpy(address,q->addr);
    cont=ask_info("Consultar o modificar un cliente...",
                  "Consultando y/o",title,
                  "Nombre del cliente:",nombre,
                  "Direccion del cliente:",address);
    if(cont) {
      tree::TREEPTR p=arbol.insert(nombre,0);
      if(p>0&&p!=q) {
        mensaje("AVISO!","El cliente especificado","no es el correcto.");
      }
      else {
        strcpy(q->nombre,nombre);
        strcpy(q->addr,address);
        return TRUE;
      }
    }
  }
  return FALSE;
}
tree::TREEPTR CDesk::buscar_cliente(char *cliente)
{
  char name[41];
  name[0]=0;
  int cont=ask_info("Localizar cliente...",
                    "Escriba el nombre del cliente que",
                    "desea localizar.",
                    "Nombre del cliente:",name);
  if(cont) {
    tree::TREEPTR q=arbol.insert(name,0);
    if(!q) mensaje("AVISO!","El cliente especificado no existe.",
                   "Verifique el nombre.");
    if(q) {
      strcpy(cliente,name);
      return q;
    }
  }
  return 0;
}
int CDesk::crea_factura()
{
  char name[41];
  name[0]=0;
  int cont=ask_info("Crear nueva factura...",
                    "Escriba el nombre del cliente para",
                    "el que desea crear la nueva factura.",
                    "Nombre del cliente:",name);
  if(cont) cont=factura(name);
  return cont;
}
tree::TREEPTR tree::maketree(char *nombre, char *addr)
{
  TREEPTR p=new nodo;
  if(!p) return NULL;
  strcpy(p->nombre,nombre);
  strcpy(p->addr,addr);
  p->numero=clientes++;
  p->left=NULL;
  p->right=NULL;
  return p;
}

Nodo::Nodo( void ) {
  Next=0;
  Prev=0;
  tope=MAXMEM-1;
  int n=MAXMEM;
  for(int q=0;q<=tope;q++)
    pila[q]=n--;
  pila[0]=0;
  Valor1=NULL;  Valor2=NULL;  Valor3=NULL;  Valor4=NULL;  Valor5=NULL;
  Valor6=NULL;  Valor7=NULL;  Valor8=NULL;  Valor9=NULL;  Valor10=NULL;
  BLK=NULL;
  _name[0]=0;
  _size=0;
  _bytes=0;
  _tipo=0;
}

Nodo::Nodo( int tipo, char *Name, int size, int bytes ) {
  Valor1=NULL;  Valor2=NULL;  Valor3=NULL;  Valor4=NULL;  Valor5=NULL;
  Valor6=NULL;  Valor7=NULL;  Valor8=NULL;  Valor9=NULL;  Valor10=NULL;
  Next=0;
  Prev=0;
  BLK=new int[bytes];
  for(int q=0; q<bytes; q++)
    BLK[q]=pila[tope--];
  strcpy(_name,Name,20);
  _size=size;
  _bytes=bytes;
  _tipo=tipo;
}

Nodo::~Nodo( void ) {
  int w,tmp;
  for(int q=_bytes-1; q>=0; q--)
    pila[++tope]=BLK[q];
  for( q=1;q<tope;q++)
    for(w=q+1;w<=tope;w++)
      if(pila[w]>pila[q]) {
        tmp=pila[q];
        pila[q]=pila[w];
        pila[w]=tmp;
      }
  if(BLK) delete []BLK;
  if(_tipo==1 ||_tipo==11) delete []Valor1;
  if(_tipo==2 ||_tipo==12) delete []Valor2;
  if(_tipo==3 ||_tipo==13) delete []Valor3;
  if(_tipo==4 ||_tipo==14) delete []Valor4;
  if(_tipo==5 ||_tipo==15) delete []Valor5;
  if(_tipo==6 ||_tipo==16) delete []Valor6;
  if(_tipo==7 ||_tipo==17) delete []Valor7;
  if(_tipo==8 ||_tipo==18) delete []Valor8;
  if(_tipo==9 ||_tipo==19) delete []Valor9;
  if(_tipo==10||_tipo==20) delete []Valor10;
}
//regresa FALSE if error:
void Terminate(char Code)
{
  if(Code) beep();
  exit(Code);
}

CDesk::CDesk( void )
{
  NBase=new Nodo;
  if(!NBase) {
    beep();
    Terminate(1);
  }
  NBase->Next=NULL;
  NBase->Prev=NULL;
  NTope=NBase;
  Mem=0;
  Campos=0;
  MemOld=1;
  CamposOld=1;
  /////////////////////
  MenuActive=NULL;
  MenuParent=NULL;
  LOCK=FALSE;
  ActiveMenuItem=0;
  ParentMenuItem=0;
  OnMenu=FALSE;
  OnDlg=FALSE;
  MenuBase=new CMenu;
  if(!MenuBase) {
    MenuActivo=NULL;
    beep();
    Terminate(1);
  }
  MenuActivo=MenuBase;
  WndBase=new CWnd;
  if(!WndBase) {
    delete MenuBase;
    MenuActivo=NULL;
    WndActiva=NULL;
    beep();
    Terminate(1);
  }
  else {
    if(WndBase->IsOK()) {
      int iXX,iYY;
      MouseInit();
      for(iYY=2;iYY<25;iYY++)
        for(iXX=1;iXX<=80;iXX++)
          print(iXX,iYY,'±', LIGHTGRAY, BLUE);
      MouseShow();
      WndActiva=WndBase;
      nTopWindow=0;
    }
    else {
      delete MenuBase;
      MenuActivo=NULL;
      delete WndBase;
      WndActiva=NULL;
      beep();
      Terminate(1);
    }
  }
}
CDesk::~CDesk( void )
{
  while(DestroyMenu(1,BY_POSITION));
  Nodo *NAux;
  Nodo *NAux2;
  NAux=NBase->Next;
  if(NAux) {
    while(NAux->Next) {
      NAux2=NAux;
      NAux=NAux->Next;
      delete NAux2;
    }
    delete NAux;
  }
  delete NBase;
  delete MenuBase;
  while(Destroy());
  delete WndActiva;
  MouseHide();
}
CWnd::CWnd( void )
{
  _nID=NULL;
  _dwStyle=NULL;
  _nState=WI_NORMAL;
  FirstMenu=FALSE;
  PlusShadowX=0;
  PlusShadowY=0;
  Name[0]=NULL;
  NextWnd=NULL;
  PrevWnd=NULL;
  Enabled=FALSE;
  iX=INIT_X;
  iY=INIT_Y;
  ioX=INIT_X;
  ioY=INIT_Y;
  BefX=INIT_X;
  BefY=INIT_Y;
  iAncho=INIT_ANCHO;
  iAlto=INIT_ALTO;
  ioAncho=INIT_ANCHO;
  ioAlto=INIT_ALTO;
  BefAncho=INIT_ANCHO;
  BefAlto=INIT_ALTO;
  _nCmdShow=NA;
  _nState=NA;
  _nID=NA;
  _dwStyle=NA;
  bMoving=FALSE;
  bActiva=OFF;
  FGColor=WHITE;
  BGColor=BLUE;
  FGColorSecond=LIGHTGRAY;
  Contenido=new unsigned char[4000];
  WndBack=new unsigned char[((iAlto*iAncho)<<1)];
  if(!WndBack||!Contenido) {
    if(WndBack) delete []WndBack;
    if(Contenido) delete []Contenido;
    WndOK=FALSE;
  }
  else WndOK=TRUE;
}
CWnd::~CWnd( void )
{
  if(Enabled==TRUE) ShowWindow(SW_HIDE);
  if(WndBack) delete []WndBack;
  if(Contenido) delete []Contenido;
}
void CWnd::GetWndPos( int &x, int &y, int &nWidth, int &nHeight)
{
  x=iX;   y=iY;
  nWidth=iAncho;
  nHeight=iAlto;
}
BOOL CDesk::Create( STRING WindowName, DWORD dwStyle, UNIT nID,
                    int x, int y, int w, int h )
{
  CWnd *WndAux;
  WndAux=WndBase;
  while(WndAux->NextWnd) {
    if(WndAux->GetWindowID()==nID) {
      BringWindowToTop(nID);
      return FALSE;
    }
    WndAux=WndAux->NextWnd;
  }
  if(WndAux->GetWindowID()==nID) {
    BringWindowToTop(nID);
    return FALSE;
  }
  WndAux=new CWnd();  // NextX, NextY, NextAncho, NextAlto
  if(WndAux) {
    if(WndAux->IsOK()) {
      int NextX, NextY, NextAncho, NextAlto;
      if(x==0||y==0||w==0||h==0) {
        if(WndActiva->PrevWnd) {
          WndActiva->GetWndPos(NextX,NextY,NextAncho,NextAlto);
          NextX+=2; NextY++; NextAncho-=2; NextAlto--;
          NextAncho-=WndActiva->PlusShadowX;
          NextAlto-=WndActiva->PlusShadowY;
        }
        else {
          NextX=INIT_X;             NextY=INIT_Y;
          NextAncho=INIT_ANCHO;     NextAlto=INIT_ALTO;
        }
      }
      else {
        if(w>MAX_ANCHO) w=MAX_ANCHO;
        if(h>MAX_ALTO) h=MAX_ALTO;
        if(x+w>MAX_X+1) x=MAX_X+1-w;
        if(y+h>MAX_Y) y=MAX_Y-h+1;
        NextX=x;
        NextY=y;
        NextAncho=w;
        NextAlto=h;
      }
      if(dwStyle&WS_SHADOWED) {
        NextAncho+=2;
        NextAlto++;
      }
      if(WndAux->MoveWindow(NextX, NextY, NextAncho, NextAlto, FALSE)) {
        WndAux->SetWindowText(WindowName);
        WndAux->SetWindowStyle(dwStyle);
        WndAux->SetWindowID(nID);
        WndActiva->NextWnd=WndAux;
        WndAux->PrevWnd=WndActiva;
        if(dwStyle&WS_MENU)  WndActiva->Turn(OFF,FALSE);
        else                 WndActiva->Turn(OFF);
        WndActiva=WndAux;
        WndActiva->NextWnd=NULL;
        nTopWindow=WndActiva->GetWindowID();
        if(dwStyle&WS_MENU)  WndActiva->FirstMenu=TRUE;
        if(dwStyle&WS_MENU)  WndActiva->EnableWindow(TRUE,FALSE);
        else                 WndActiva->EnableWindow(TRUE);
        if(dwStyle&WS_MENU)  WndActiva->Turn(ON,FALSE);
        else                 WndActiva->Turn(ON);
        return TRUE;
      }
      else {
        beep();
        delete WndAux;
        return FALSE;
      }
    }
  }
  beep();
  return FALSE;
}
BOOL CDesk::Destroy( void )
{
  if(!WndActiva->PrevWnd) return FALSE;
  CWnd *WndAux;
  WndAux=WndActiva->PrevWnd;
  MouseHide();
  delete WndActiva;
  OnDlg=FALSE;
  WndActiva=WndAux;
  WndActiva->NextWnd=NULL;
  nTopWindow=WndActiva->GetWindowID();
  if(WndActiva->IsWindowEnabled()==TRUE) {
    WndActiva->Turn(ON);
    MouseShow();
  }
  if(!WndActiva->PrevWnd) return FALSE;
  return TRUE;
}
BOOL CWnd::EnableWindow( BOOL bEnable, unsigned char far *screen )
{
  BOOL aux=Enabled;
  if(Enabled==FALSE&&bEnable==TRUE) {
    // DIBUJAR LA VENTANA
    if(screen) ShowWindow(SW_SHOW, screen);
  }
  if(Enabled==TRUE&&bEnable==FALSE) {
    // OCULTAR VENTANA
    if(screen) ShowWindow(SW_HIDE, screen);
  }
  Enabled=bEnable;
  return aux;
}

BOOL CDesk::BringWindowToTop( UNIT nID )
{
  BOOL erase=FALSE;
  unsigned char far *screen;
  unsigned char far *screen1=(unsigned char *) MK_FP(0xB800, 0);
  screen = new unsigned char [4000];
  if(!screen) screen=screen1;
  else erase=1;
  if(nID!=nTopWindow) {
    CWnd *WndAux;
    WndAux=WndActiva->PrevWnd;
    while(WndAux->PrevWnd) {     //WndAux->IsWindowEnabled()==TRUE) {
      if(WndAux->GetWindowID()==nID) break;
      WndAux=WndAux->PrevWnd;
    }
    if(WndAux->GetWindowID()==nID) {
      MouseHide();
      if(erase==TRUE)
        for(int i=0; i<4000; i++)
         screen[i]=screen1[i];
      WndActiva->Turn(OFF,screen);
      CWnd *WndAux2;
      WndAux2=WndActiva;
      while(WndAux2->GetWindowID()!=nID) {
        WndAux2->EnableWindow(FALSE, screen);
        WndAux2=WndAux2->PrevWnd;
      }
      WndAux2->EnableWindow(FALSE, screen);
      CWnd *Prev = WndAux->PrevWnd;
      CWnd *Next = WndAux->NextWnd;
      Prev->NextWnd=Next;
      Next->PrevWnd=Prev;
      WndActiva->NextWnd=WndAux;
      WndAux->PrevWnd=WndActiva;
      WndAux->NextWnd=NULL;
      WndAux2=Next;
      while(WndAux2->NextWnd) {
        WndAux2->EnableWindow(TRUE, screen);
        WndAux2=WndAux2->NextWnd;
      }
      WndAux2->EnableWindow(TRUE, screen);
      WndActiva = WndAux;
      WndActiva->Turn(ON,screen);
      nTopWindow = nID;
      if(erase==TRUE)
        for(int i=0; i<4000; i++)
          screen1[i]=screen[i];
      MouseShow();
    }
    else {
      beep();
      if(erase==TRUE) delete []screen;
      return FALSE;
    }
  }
  if(erase==TRUE) delete []screen;
  return TRUE;
}
// returns TRUE if OK  (zero on error)
BOOL CWnd::MoveWindow( int x, int y,
                       int nWidth, int nHeight, BOOL bRepaint,
                       unsigned char far *screen)
{
  if(nWidth==0) nWidth=iAncho;
  if(nHeight==0) nHeight=iAlto;
  if(x<MIN_X) x = MIN_X;
  if(y<MIN_Y) y = MIN_Y;
  if(x>MAX_X) x = MAX_X;
  if(y>MAX_Y) y = MAX_Y;
  if(nWidth<MIN_ANCHO) nWidth = MIN_ANCHO;
  if(nHeight<MIN_ALTO) nHeight = MIN_ALTO;
  if(nWidth>MAX_ANCHO) nWidth = MAX_ANCHO;
  if(nHeight>MAX_ALTO) nHeight = MAX_ALTO;
  if(nWidth+x>MAX_X) nWidth=MAX_X-x+1;
  if(nHeight+y>MAX_Y) nHeight=MAX_Y-y+1;
  if(x==iX&&y==iY&&nWidth==iAncho&&nHeight==iAlto) return TRUE;
  _nState=WI_NORMAL;
//  unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0);
  unsigned char *NewWndBack;
  NewWndBack=new unsigned char[((nHeight*nWidth)<<1)];
  if(!NewWndBack) return FALSE;
  iX=x;  iY=y;
  iAncho=nWidth;
  iAlto=nHeight;
  if(bRepaint==FALSE) {
    delete []WndBack;
    WndBack=NewWndBack;
    ioX=iX;
    ioY=iY;
    ioAncho=iAncho;
    ioAlto=iAlto;
    return TRUE;
  }
  MouseHide();
  int iXX,iYY,difx,dify,i1,i2,is1,is2;
  for(iYY=0;iYY<ioAlto;iYY++)
    for(iXX=0;iXX<ioAncho;iXX++) {
      if((iYY+ioY<iY||iYY+ioY>=iY+iAlto)||
         (iXX+ioX<iX||iXX+ioX>=iX+iAncho)) {
        i1=(((((iYY+ioY-1)<<4)+((iYY+ioY-1)<<6))+(iXX+ioX-1))<<1);
        i2=(((((iYY+ioY-1)<<4)+((iYY+ioY-1)<<6))+(iXX+ioX-1))<<1)+1;
        is1=((iYY*ioAncho+iXX)<<1);
        is2=((iYY*ioAncho+iXX)<<1)+1;
        screen[i1]=WndBack[is1];
        screen[i2]=WndBack[is2];
      }
    }
  difx=iX-ioX;
  dify=iY-ioY;
  for(iYY=0;iYY<iAlto;iYY++)
    for(iXX=0;iXX<iAncho;iXX++) {
      if((iYY+iY>=ioY&&iYY+iY<ioY+ioAlto)&&
         (iXX+iX>=ioX&&iXX+iX<ioX+ioAncho)) {
        i1=((iYY*iAncho+iXX)<<1);
        i2=((iYY*iAncho+iXX)<<1)+1;
        is1=(((iYY+dify)*ioAncho+(iXX+difx))<<1);
        is2=(((iYY+dify)*ioAncho+(iXX+difx))<<1)+1;
        NewWndBack[i1]=WndBack[is1];
        NewWndBack[i2]=WndBack[is2];
      }
      else {
        i1=((iYY*iAncho+iXX)<<1);
        i2=((iYY*iAncho+iXX)<<1)+1;
        is1=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1);
        is2=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1)+1;
        NewWndBack[i1]=screen[is1];
        NewWndBack[i2]=screen[is2];
      }
    }
  delete []WndBack;
  WndBack=NewWndBack;
  if(bRepaint!=10) PaintWindow();
  MouseShow();
  ioX=iX;
  ioY=iY;
  ioAncho=iAncho;
  ioAlto=iAlto;
  return 10;
}
 // Return:  zero  if Error
BOOL CWnd::ShowWindow( UNIT nCmdShow, unsigned char far *screen )
{
//  unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0);
  if(_nID==0) return 0;
  int iXX,iYY,i1,i2,is1,is2;
  if(nCmdShow==SW_HIDE) {
    for(iYY=0;iYY<iAlto;iYY++)
      for(iXX=0;iXX<iAncho;iXX++){
        i1=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1);
        i2=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1)+1;
        is1=((iYY*iAncho+iXX)<<1);
        is2=((iYY*iAncho+iXX)<<1)+1;
        screen[i1]=WndBack[is1];
        screen[i2]=WndBack[is2];
      }
    return TRUE;
  }
  if(nCmdShow==SW_MINIMIZE) {
    BefX=iX;            BefY=iY;
    BefAncho=iAncho;    BefAlto=iAlto;
    if(MoveWindow(MIN_X,MIN_Y,MIN_ANCHO+PlusShadowX,MIN_ALTO+PlusShadowY)) {  //TRUE=OK
      _nState=WI_ICONIC;
      MouseHide();
      PaintWindow(screen);
      MouseShow();
      return TRUE;
    }
    return FALSE;
  }
  if(nCmdShow==SW_MAXIMIZE) {
    BefX=iX;            BefY=iY;
    BefAncho=iAncho;    BefAlto=iAlto;
    if(MoveWindow(MIN_X,MIN_Y,MAX_ANCHO,MAX_ALTO)) {  //TRUE=OK
      _nState=WI_ZOOMED;
      MouseHide();
      PaintWindow(screen);
      MouseShow();
      return TRUE;
    }
    return FALSE;
  }
  if(nCmdShow==SW_RESTORE) {
    _nState=WI_NORMAL;
    if(MoveWindow(BefX,BefY,BefAncho,BefAlto)) {  //TRUE=OK
      MouseHide();
      PaintWindow( screen);
      MouseShow();
      return TRUE;
    }
    return FALSE;
  }
  if(nCmdShow==SW_SHOW) {
    for(iYY=0;iYY<iAlto;iYY++)
      for(iXX=0;iXX<iAncho;iXX++){
        i1=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1);
        i2=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1)+1;
        is1=((iYY*iAncho+iXX)<<1);
        is2=((iYY*iAncho+iXX)<<1)+1;
        WndBack[is1]=screen[i1];
        WndBack[is2]=screen[i2];
      }
    PaintWindow( screen);
  }
  return TRUE;
}

void CWnd::PaintWindow(unsigned char far *screen )
{
//  unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0);
  int iXX,iYY,FC, i1,i2,is1, AcX=4, AcXX=2;
  char C0,C1,C2,C3,C4,C5,C6,C7,C8,C9;
  C0=C1=C2=C3=C4=C5=C6=C7=C8=C9=' ';
  if(bActiva==FALSE||bMoving==TRUE) {
    C0='Ä'; C1='Ä'; C2='³'; C3='³'; C4='Ú'; C5='¿'; C6='À'; C7='Ù'; C8='['; C9=']';
    if(bActiva==FALSE) FC=FGColorSecond;
    else FC=LIGHTGREEN;
  }
  else {
    if(_dwStyle&WS_BORDER) { C0='Ä'; C1='Ä'; C2='³'; C3='³'; C4='Ú'; C5='¿'; C6='À'; C7='Ù'; C8='['; C9=']'; }
    if(_dwStyle&WS_DLGFRAME) { C0='Í'; C1='Í'; C2='º'; C3='º'; C4='É'; C5='»'; C6='È'; C7='¼'; C8='['; C9=']'; }
    FC=FGColor;
  }
  if(_dwStyle&WS_FATFRAME) {
    C0='Í'; C1='Í'; C2='º'; C3='º'; C4='þ'; C5='þ'; C6='þ'; C7='þ'; C8='µ'; C9='Æ';
  }
  if((_dwStyle&WS_THICKFRAME)&&(bActiva==TRUE)) C7='/';
  waitretrace();
  for(iXX=iX+1+PlusX;iXX<iX+iAncho-1-PlusShadowX-PlusX;iXX++) {
    print(iXX, iY, C0, FC, BGColor, screen);
    print(iXX, iY+iAlto-1-PlusShadowY, C1, FC, BGColor, screen);
  }
  for(iYY=iY+1;iYY<iY+iAlto-1-PlusShadowY;iYY++) {
    print(iX+PlusX, iYY, C2, FC, BGColor, screen);
    print(iX+iAncho-1-PlusShadowX-PlusX, iYY, C3, FC, BGColor, screen);
  }
  print(iX+PlusX, iY, C4, FC, BGColor, screen);
  print(iX+iAncho-1-PlusShadowX-PlusX, iY, C5, FC, BGColor, screen);
  print(iX+PlusX, iY+iAlto-1-PlusShadowY, C6, FC, BGColor, screen);
  print(iX+iAncho-1-PlusShadowX-PlusX, iY+iAlto-1-PlusShadowY, C7, FC, BGColor, screen);
  if(PlusShadowX) {
    for(iXX=0;iXX<iAncho;iXX++) {
      iYY=iAlto-1;
      i1=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1);
      i2=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1)+1;
      is1=((iYY*iAncho+iXX)<<1);
      screen[i1]=WndBack[is1];
      if(iXX<2) screen[i2]=WndBack[is1+1];
      else screen[i2]=DARKGRAY;
    }
    for(iYY=0;iYY<iAlto;iYY++) {
      for(iXX=iAncho-2;iXX<iAncho; iXX++) {
        i1=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1);
        i2=(((((iYY+iY-1)<<4)+((iYY+iY-1)<<6))+(iXX+iX-1))<<1)+1;
        is1=((iYY*iAncho+iXX)<<1);
        screen[i1]=WndBack[is1];
        if(iYY==0) screen[i2]=WndBack[is1+1];
        else screen[i2]=DARKGRAY;
      }
    }
  }
  if(PlusX) {
    for(iYY=0;iYY<iAlto;iYY++)
      if(iYY+iY<iY+iAlto-PlusShadowY) {
        print(iX,iYY+iY,' ',FGColor, BGColor,screen);
        print(iX+iAncho-PlusShadowX-PlusX,iYY+iY,' ',FGColor, BGColor,screen);
      }
  }
  if((_dwStyle&WS_THICKFRAME)&&(bActiva==TRUE))
    print(iX+iAncho-2-PlusShadowX-PlusX, iY+iAlto-1-PlusShadowY, C7, FC, BGColor, screen);
  if(bActiva==TRUE&&bMoving==FALSE) {
    if(!(_dwStyle&WS_NOCLOSEBOX)) {
      print(iX+AcXX+PlusX, iY, C8, FC, BGColor, screen);
      print(iX+AcXX+2+PlusX, iY, C9, FC, BGColor, screen);
      print(iX+AcXX+1+PlusX, iY, 'þ', LIGHTGREEN, BGColor, screen);
      AcX+=4;
      AcXX+=4;
    }
    if(_dwStyle&WS_MAXIMIZEBOX) {
      print(iX+iAncho-5-PlusShadowX-PlusX, iY, C8, FC, BGColor, screen);
      print(iX+iAncho-3-PlusShadowX-PlusX, iY, C9, FC, BGColor, screen);
      if((_nState&WI_ZOOMED)||(_nState&WI_ICONIC))
        print(iX+iAncho-4-PlusShadowX-PlusX, iY, 18, LIGHTGREEN, BGColor, screen);
      else
        print(iX+iAncho-4-PlusShadowX-PlusX, iY, 24, LIGHTGREEN, BGColor, screen);
      AcX+=4;
    }
    int a=8,b=6,c=7;
    if((_dwStyle&WS_MINIMIZEBOX)&&(!(_nState&WI_ICONIC))) {
      if(!(_dwStyle&WS_MAXIMIZEBOX)) {a=5;b=3;c=4;}
      print(iX+iAncho-a-PlusShadowX-PlusX, iY, C8, FC, BGColor, screen);
      print(iX+iAncho-b-PlusShadowX-PlusX, iY, C9, FC, BGColor, screen);
      print(iX+iAncho-c-PlusShadowX-PlusX, iY, 25, LIGHTGREEN, BGColor, screen);
      AcX+=4;
    }
  }
  if(bMoving==FALSE) {
    if(_dwStyle&WS_WINDOWID) {
      char ID[5];
      itoa(_nID,ID,10);
      print(iX+AcXX+PlusX, iY, ID, FC, BGColor, screen);
      if(_nID<10) {
        AcX+=3;
        AcXX+=2;
      }
      else {
        AcX+=3;
        AcXX+=3;
      }
    }
    if(_dwStyle&WS_CAPTION) {
      int q=0,maximo;
      char *Nameb;
      Nameb=Name;
      maximo=iAncho-AcX-PlusX-PlusShadowX-1;
      if(maximo>strlen(Name)) maximo=strlen(Name);
      while(*Nameb&&q<maximo) {
        print(iX+1+AcXX+PlusX+q,iY,*Nameb,FC,BGColor,screen);
        Nameb++;
        q++;
      }
      if(maximo>0) {
      print(iX+AcXX+PlusX,iY,' ',FC,BGColor,screen);
      print(iX+1+AcXX+PlusX+maximo,iY,' ',FC,BGColor,screen);
      }
    }
  }
  Display(screen);
}

CWnd* CWnd::GetNextWindow( UNIT nFlag )
{
  if(nFlag==GW_HWNDNEXT) return NextWnd;
  return PrevWnd;
}
void CWnd::Display( unsigned char far *screen )
{
  int iXX,iYY, FGC, BGC, aux;
  char C;
  for(iYY=1;iYY<iAlto-1-PlusShadowY;iYY++)
    for(iXX=1+PlusX;iXX<iAncho-1-PlusShadowX-PlusX;iXX++) {
      C=Contenido[(((((iYY-1)<<4)+((iYY-1)<<6))+(iXX-1))<<1)];  //c
      aux=Contenido[(((((iYY-1)<<4)+((iYY-1)<<6))+(iXX-1))<<1)+1];  //color
      FGC=(aux&0x000f);
      BGC=((aux&0x00f0)>>4);
      print(iXX+iX,iYY+iY,C,FGC,BGC,screen);
    }
}
BOOL CDesk::Cascade( void )
{
  CWnd *WndAux;
  WndAux=WndBase->NextWnd;
  if(!WndAux) return TRUE;
  int NextX=INIT_X;          int NextY=INIT_Y;
  int NextAncho=INIT_ANCHO;  int NextAlto=INIT_ALTO;
  while(WndAux->NextWnd) {
    cout<<endl<<WndAux->GetWindowID();
    beep();
    getch();
// NO FUNCIONA PORQUE CADA VEZ QUE SE LLAMA A BRING... y A MOVE...
// SE CAMBIA EL ESTADO DE WndAux->NextWnd!! :)
/*    BringWindowToTop(WndAux->GetWindowID());
    WndActiva->MoveWindow(NextX,NextY,NextAncho,NextAlto);
    NextX+=2;           NextY++;
    NextAncho-=2;       NextAlto--;*/
    WndAux=WndAux->NextWnd;
  }
  BringWindowToTop(WndAux->GetWindowID());
  WndAux->MoveWindow(NextX,NextY,NextAncho,NextAlto);
  return TRUE;
}
UNIT CDesk::ResetMenu( void )
{
  int Cont=TRUE;
  UNIT ToCall=0;
  if(MenuActive->GetMenuState()==MF_ENABLED)
    ToCall=ActiveMenuItem;
  if(ParentMenuItem&&!ActiveMenuItem&&MouseY==1) {
    if(MenuParent->NextMenu) {
      UNIT Item=(MenuParent->NextMenu)->nParent;
      if(Item==ParentMenuItem) {
        LOCK=TRUE;
        Cont=FALSE;
        MenuActive=MenuParent->NextMenu;
        ActiveMenuItem=(MenuParent->NextMenu)->GetMenuItemID();
        MenuActive->TurnMenuItem(ON);
        OldActive=ActiveMenuItem;
        MouseShow();
      }
      else {
        if(MenuParent->GetMenuState()==MF_ENABLED)
          ToCall=ParentMenuItem;
        WndActiva->EnableWindow(FALSE,FALSE);
      }
    }
    else {
      if(MenuParent->GetMenuState()==MF_ENABLED)
        ToCall=ParentMenuItem;
      WndActiva->EnableWindow(FALSE,FALSE);
    }
  }
  if(!ParentMenuItem)
      WndActiva->EnableWindow(FALSE,FALSE);
  if(Cont&&LOCK==FALSE) {
    if(ActiveMenuItem) MenuActive->TurnMenuItem(OFF);
    Destroy();
    if(ParentMenuItem) {
      MnuWnd=FALSE;
      MenuParent->TurnMenuItem(OFF);
    }
    for(int iXX=10;iXX<=80;iXX++)
      print(iXX,25,' ', MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(13,25,"F1", RED, MenuBase->GetBGColor());
    print(16,25,"Ayuda", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(23,25,"F5", RED, MenuBase->GetBGColor());
    print(26,25,"Maximiza", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    print(36,25,"Alt-X", RED, MenuBase->GetBGColor());
    print(42,25,"Salir", MenuBase->GetFGColor(), MenuBase->GetBGColor());
    MouseShow();
    MenuActive=MenuBase;
    while(MenuActive->NextMenu) {
      MenuActive->Enabled=FALSE;
      MenuActive=MenuActive->NextMenu;
    }
    MenuActive->Enabled=FALSE;
    MenuActive=NULL;
    MenuParent=NULL;
    ActiveMenuItem=0;
    ParentMenuItem=0;
    OldActive=0;
    OldParent=0;
    OnMenu=0;
  }
  return ToCall;
}

BOOL CDesk::OnFly( void ) {
  static unsigned int LBON, LBONLOCK, Accion;
  static int XDif, YDif;
  unsigned char Code;
  struct  time t;
  char time[20];
  char oldtime[20];
  int XOld, YOld, AnchoOld, AltoOld;
  CWnd *WndAux;
  MouseActualiza();
      char nums[20];
      gettime(&t);
      time[0]=0;
      if(t.ti_hour<10) strcat(time," ");
      itoa(t.ti_hour,time,10);
      strcat(time,":");
      if(t.ti_min<10) strcat(time,"0");
      itoa(t.ti_min,nums,10);
      strcat(time,nums);
      strcat(time,":");
      if(t.ti_sec<10) strcat(time,"0");
      itoa(t.ti_sec,nums,10);
      strcat(time,nums);
      if(strcmp(oldtime,time)) {
        strcpy(oldtime,time);
        if(MouseY==25&&MouseX<=9) MouseHide();
        print(2,25,time,BLACK, LIGHTGRAY);
        MouseShow();
      }
  if(Accion&&OnMenu==FALSE) {
    if(MouseX>MAX_X) MouseX=MAX_X;
    if(MouseY>MAX_Y) MouseY=MAX_Y;
    if(MouseX<MIN_X) MouseX=MIN_X;
    if(MouseY<MIN_Y) MouseY=MIN_Y;
  }
  if(LB==TRUE) {
     if(OnMenu==FALSE) {
       if(MouseY==1&&!OnDlg) {
         if(IsMenuHere(MouseX,1)) {
           OnMenu=TRUE;
           MenuActive=NULL;
           MenuParent=NULL;
           ActiveMenuItem=0;
           ParentMenuItem=0;
           if(!Create(" ",WS_MENUED,100)) {
             beep();
             OnMenu=FALSE;
           }
         }
       }
       if(LBONLOCK==TRUE) {
         Accion=IH_TOMOVE;
         LBONLOCK=FALSE;
       }
       if(LBON==FALSE&&LOCK==FALSE) {
         LBON=TRUE;
         WndAux=WndActiva;
         while(WndAux->PrevWnd) {
           Accion=WndAux->IsHere(MouseX,MouseY);
           if(Accion) {
             if(Accion==IH_TOACTIVE) {
               if(OnDlg==TRUE) {
                 OnDlg=FALSE;
                 Destroy();
               }
               BringWindowToTop(WndAux->GetWindowID());
             }
             if(Accion==IH_TOACTIVE_MOVE) {
               if(OnDlg==TRUE) {
                 OnDlg=FALSE;
                 Destroy();
               }
               LBONLOCK=TRUE;
               BringWindowToTop(WndAux->GetWindowID());
             }
             if((Accion&IH_TORESIZE)||Accion==IH_TOMOVE||Accion==IH_TOACTIVE_MOVE)
               WndActiva->BM(TRUE);
             XDif=MouseX-WndAux->iX;
             YDif=MouseY-WndAux->iY;
             break;
           }
           WndAux=WndAux->PrevWnd;
         }
       }
     }
     if(OnMenu==TRUE) {
       int AC=WndActiva->IsHere(MouseX,MouseY);
       if(AC==FALSE&&LOCK==TRUE) {
         LOCK=FALSE;
         ResetMenu();
         return TRUE;
       }
       LOCK=FALSE;
       MenuSearchStuff( MouseX, MouseY );
       return TRUE;
     }
     int PlusShadowX,PlusShadowY;
     PlusShadowX=WndActiva->PlusShadowX;
     PlusShadowY=WndActiva->PlusShadowY;
     switch(Accion&0x0fff) {
       case IH_TOMOVE:
            AnchoOld=WndActiva->iAncho;
            AltoOld=WndActiva->iAlto;
            if(MouseX-XDif-1>MAX_X-AnchoOld) MouseX=MAX_X-AnchoOld+XDif+1;
            if(MouseY-YDif-1>MAX_Y-AltoOld) MouseY=MAX_Y-AltoOld+YDif+1;
            WndActiva->MoveWindow(MouseX-XDif,MouseY-YDif);
            break;
       case IH_TORESIZE:
            switch((Accion&0xf000)>>12) {
              case 1: XOld=WndActiva->iX;
                      YOld=WndActiva->iY;
                      AnchoOld=WndActiva->iAncho;
                      AltoOld=WndActiva->iAlto;
                      if(MouseX>XOld+AnchoOld-MIN_ANCHO-PlusShadowX) {
                        MouseX=XOld+AnchoOld-MIN_ANCHO-PlusShadowX;
                        AnchoOld=MIN_ANCHO+PlusShadowX; }
                      else AnchoOld+=XOld-MouseX;
                      if(MouseY>YOld+AltoOld-MIN_ALTO-PlusShadowY) {
                        MouseY=YOld+AltoOld-MIN_ALTO-PlusShadowY;
                        AltoOld=MIN_ALTO+PlusShadowY; }
                      else AltoOld+=YOld-MouseY;
                      Dif=WndActiva->MoveWindow(MouseX,
                                            MouseY,
                                            AnchoOld,
                                            AltoOld,10);
                      break;
              case 2: XOld=WndActiva->iX;
                      YOld=WndActiva->iY;
                      AltoOld=WndActiva->iAlto;
                      if(MouseY>YOld+AltoOld-MIN_ALTO-PlusShadowY) {
                        MouseY=YOld+AltoOld-MIN_ALTO-PlusShadowY;
                        AltoOld=MIN_ALTO+PlusShadowY; }
                      else AltoOld+=YOld-MouseY;
                      MouseX=MouseX-XOld+1+PlusShadowX;
                      if(MouseX-PlusShadowX<MIN_ANCHO)
                        MouseX=MIN_ANCHO+PlusShadowX;
                      Dif=WndActiva->MoveWindow(XOld,
                                            MouseY,
                                            MouseX,
                                            AltoOld,10);
                      break;
              case 3: XOld=WndActiva->iX;
                      YOld=WndActiva->iY;
                      AnchoOld=WndActiva->iAncho;
                      if(MouseX>XOld+AnchoOld-MIN_ANCHO-PlusShadowX) {
                        MouseX=XOld+AnchoOld-MIN_ANCHO-PlusShadowX;
                        AnchoOld=MIN_ANCHO+PlusShadowX; }
                      else AnchoOld+=XOld-MouseX;
                      MouseY=MouseY-YOld+1+PlusShadowY;
                      if(MouseY-PlusShadowY<MIN_ALTO)
                        MouseY=MIN_ALTO+PlusShadowY;
                      Dif=WndActiva->MoveWindow(MouseX,
                                            YOld,
                                            AnchoOld,
                                            MouseY,10);
                      break;
              case 4: XOld=WndActiva->iX;
                      YOld=WndActiva->iY;
                      MouseX=MouseX-XOld+1+PlusShadowX;
                      if(MouseX-PlusShadowX<MIN_ANCHO)
                        MouseX=MIN_ANCHO+PlusShadowX;
                      MouseY=MouseY-YOld+1+PlusShadowY;
                      if(MouseY-PlusShadowY<MIN_ALTO)
                        MouseY=MIN_ALTO+PlusShadowY;
                      Dif=WndActiva->MoveWindow(XOld,
                                            YOld,
                                            MouseX,
                                            MouseY,10);
                      break;
            }
            if(Dif==10) {
              MouseHide();
              if(WndActiva->GetWindowID()==1) MenuAccion(30);
              MouseHide();
              WndActiva->PaintWindow();
              MouseShow();
            }
            break;
       case IH_TORESTORE:
            Accion=0;
            WndActiva->ShowWindow(SW_RESTORE);
            break;
       case IH_TOMINIMIZE:
            Accion=0;
            WndActiva->ShowWindow(SW_MINIMIZE);
            break;
       case IH_TOMAXIMIZE:
            Accion=0;
            WndActiva->ShowWindow(SW_MAXIMIZE);
            break;
       case IH_TOCLOSE:
            Accion=0;
            MouseHide();
            Destroy();
            MouseShow();
            break;
     }
  }
  else {
    WndActiva->BM(FALSE);
    LBON=FALSE;
    LBONLOCK=FALSE;
    Code = Get_Scan_Code();
    if(Code) {
      if(OnMenu&&LOCK==TRUE) {
        MoveMenu(Code);
        CMenu *MenuAux=MenuBase->NextMenu;
        if(MenuAux) {
          if(Get_Control_Keys(ALT)) {
            while(MenuAux->NextMenu) {
              if(MenuAux->GetMenuLevel()==1&&MenuAux->FastKey==Code) break;
              MenuAux=MenuAux->NextMenu;
            }
            if(MenuAux->GetMenuLevel()==1&&MenuAux->FastKey==Code) {
              if(ParentShow(MenuAux)) return FALSE;
              OldParent=ParentMenuItem;
              if((MenuAux->NextMenu)->nParent==ParentMenuItem) {
                MenuActive=MenuAux->NextMenu;
                ActiveMenuItem=MenuActive->GetMenuItemID();
                OldActive=ActiveMenuItem;
                MenuActive->TurnMenuItem(ON);
                MouseShow();
              }
            }
          }
          else {
            while(MenuAux->NextMenu) {
              if(MenuAux->nParent==ParentMenuItem&&MenuAux->FastKey==Code) break;
              MenuAux=MenuAux->NextMenu;
            }
            if(MenuAux->nParent==ParentMenuItem&&MenuAux->FastKey==Code) {
              if(MenuActive) {
                ActiveMenuItem=MenuAux->GetMenuItemID();
                MenuActive->TurnMenuItem(OFF);
                MenuActive=MenuAux;
                MenuActive->TurnMenuItem(ON);
                OldActive=ActiveMenuItem;
                Code=28;
              }
            }
          }
        }
        if(Code==57||Code==28) LOCK=FALSE;  // 57=SPACE   28=ENTER
        // Si se presionan los F1...F10 o ESC termina:
        if(Code==1||Code==45||
          (Code>=104&&Code<=113)||(Code>=59&&Code<=68)) {
          MouseY=2;
          MenuActive->TurnMenuItem(OFF);
          MenuActive=NULL;
          ActiveMenuItem=0;
          LOCK=FALSE;
        }
      }
      else {
        if(Get_Control_Keys(ALT)) {
          CMenu *MenuAux=MenuBase->NextMenu;
          if(MenuAux) {
            while(MenuAux->NextMenu) {
              if(MenuAux->GetMenuLevel()==1&&MenuAux->FastKey==Code) break;
              MenuAux=MenuAux->NextMenu;
            }
            if(MenuAux->GetMenuLevel()==1&&MenuAux->FastKey==Code) {
              OnMenu=TRUE;
              LOCK=TRUE;
              MenuActive=NULL;
              MenuParent=NULL;
              ActiveMenuItem=0;
              ParentMenuItem=0;
              if(!Create(" ",WS_MENUED,100)) {
                beep();
                OnMenu=FALSE;
              }
              if(ParentShow(MenuAux)) return FALSE;
              OldParent=ParentMenuItem;
              if((MenuAux->NextMenu)->nParent==ParentMenuItem) {
                MenuActive=MenuAux->NextMenu;
                ActiveMenuItem=MenuActive->GetMenuItemID();
                OldActive=ActiveMenuItem;
                MenuActive->TurnMenuItem(ON);
                MouseShow();
              }
            }
          }
        }
      }
    }
    if(OnMenu&&LOCK==FALSE) {
      if(!MenuAccion(ResetMenu())) return FALSE;
    }
    Accion=FALSE;
    if(!OnMenu&&Code) {
       switch(Code) {
         case 45: if(Get_Control_Keys(ALT)) return FALSE;
         case 59: MenuAccion(29);
                  break;
         case 1: if(OnDlg) {
                   OnDlg=FALSE;
                   MouseHide();
                   Destroy();
                   MouseShow();
                 }
                 break;
         case 63:
            if(WndActiva->IsZoomed()==TRUE)
              WndActiva->ShowWindow(SW_RESTORE);
            else
              WndActiva->ShowWindow(SW_MAXIMIZE);
            break;
         case 106:
            MouseHide();
            if(!Destroy()) return FALSE;
            MouseShow();
            break;
       }
     }
  }
return TRUE;
}

UNIT CWnd::IsHere( int x, int y )
{
  if(x>=iX&&x<iX+iAncho-PlusShadowX&&y>=iY&&y<iY+iAlto-PlusShadowY){
    if(bActiva==TRUE) {
      if(_dwStyle&WS_NOMOVING) return IH_TONONE;
      if(y==iY) {
        if(x==iX&&(_dwStyle&WS_THICKFRAME)) return IH_TORESIZEa;
        if(x==iX+iAncho-1-PlusShadowX&&(_dwStyle&WS_THICKFRAME)) return IH_TORESIZEb;
        if(x==iX+2&&((_dwStyle&WS_NOCLOSEBOX)==FALSE)) return IH_TOCLOSE;
        if(x==iX+3&&((_dwStyle&WS_NOCLOSEBOX)==FALSE)) return IH_TOCLOSE;
        if(x==iX+4&&((_dwStyle&WS_NOCLOSEBOX)==FALSE)) return IH_TOCLOSE;
        if((x==iX+iAncho-8-PlusShadowX)&&(_dwStyle&WS_MINIMIZEBOX)&&(_dwStyle&WS_MAXIMIZEBOX))
            if(!(_nState&WI_ICONIC))
              return IH_TOMINIMIZE;
        if((x==iX+iAncho-7-PlusShadowX)&&(_dwStyle&WS_MINIMIZEBOX)&&(_dwStyle&WS_MAXIMIZEBOX))
            if(!(_nState&WI_ICONIC))
              return IH_TOMINIMIZE;
        if((x==iX+iAncho-6-PlusShadowX)&&(_dwStyle&WS_MINIMIZEBOX)&&(_dwStyle&WS_MAXIMIZEBOX))
            if(!(_nState&WI_ICONIC))
              return IH_TOMINIMIZE;
        if((x==iX+iAncho-5-PlusShadowX)||(x==iX+iAncho-4-PlusShadowX)||(x==iX+iAncho-3-PlusShadowX)) {
          if((_nState&WI_ICONIC)||(_nState&WI_ZOOMED)&&(_dwStyle&WS_MINIMIZEBOX)) return IH_TORESTORE;
          if(!(_dwStyle&WS_MAXIMIZEBOX)) {
            if(_dwStyle&WS_MINIMIZEBOX)
              return IH_TOMINIMIZE;
          }
          else
            return IH_TOMAXIMIZE;
        }
        return IH_TOMOVE;
      }
      if(y==iY+iAlto-1-PlusShadowY) {
        if(x==iX&&(_dwStyle&WS_THICKFRAME)) return IH_TORESIZEc;
        if(x>=iX+iAncho-2-PlusShadowX&&(_dwStyle&WS_THICKFRAME)) {
          MousePos(iX+iAncho-1-PlusShadowX,iY+iAlto-1-PlusShadowY);
          return IH_TORESIZEd;
        }
      }
      if(_dwStyle&WS_FATFRAME) return IH_TOMOVE;
      return IH_TONONE;
    }
    else {
      if(y==iY||y==iY+iAlto-1-PlusShadowY||x==iX||x==iX+iAncho-1-PlusShadowY) {
        if(_dwStyle&WS_NOMOVING) return IH_TOACTIVE;
        else return IH_TOACTIVE_MOVE;
      }
      return IH_TOACTIVE;
    }
  }
  return FALSE;
}

void CWnd::Turn( BOOL bState, unsigned char far *screen )
{
  if(bState!=bActiva) {
    bActiva=bState;
    if(screen) PaintWindow( screen);
  }
}

void CWnd::SetWindowStyle( DWORD dwStyle ) {
  if(dwStyle&WS_SHADOWED) {
    PlusShadowX=2;
    PlusShadowY=1;
  }
  else {
    PlusShadowX=0;
    PlusShadowY=0;
  }
  if(dwStyle&WS_MENU) {
    if(!(dwStyle&WS_NOMOVING)) dwStyle&=WS_NOMOVING;
    PlusX=1;
  }
  else PlusX=0;

  switch(dwStyle&0xf000) {
    case    WS_WHITE:
            BGColor=LIGHTGRAY;
            FGColor=WHITE;
            FGColorSecond=BLACK;
            break;
    case    WS_GRAY:
            BGColor=LIGHTGRAY;
            FGColor=BLACK;
            FGColorSecond=BLACK;
            break;
    case    WS_RED:
            BGColor=RED;
            FGColor=WHITE;
            FGColorSecond=LIGHTGRAY;
            break;
    case    WS_CYAN:
            BGColor=CYAN;
            FGColor=WHITE;
            FGColorSecond=BLUE;
            break;
    default :
            BGColor=BLUE;
            FGColor=WHITE;
            FGColorSecond=LIGHTGRAY;
            break;
  }
  _dwStyle=dwStyle&0x0fff;
  int iYY, iXX, i;
  for(iYY=0;iYY<25;iYY++)
    for(iXX=0;iXX<80;iXX++){
      i=((iYY*80+iXX)<<1);
      Contenido[i]=' ';
      Contenido[i+1]=(BGColor<<4)+FGColor;
    }

}
///////////////////////  M E N U E S  ///////////////////////////

CMenu::CMenu ( void ) {
  _nID=0;
  _nState=MF_ENABLED;
  _nLevel=NA;
  iX=1;
  iY=1;
  FastKey=0;
  iMenuAlto=0;
  iAncho=0;
  nParent=0;
  Name[0]=NULL;
  Enabled=FALSE;
  NextMenu=NULL;
  PrevMenu=NULL;
  FGColor=BLACK;
  FGColorSecond=RED;
  BGColor=LIGHTGRAY;
  BGColorSecond=GREEN;
}
CMenu::~CMenu( void ) {
}

BOOL CDesk::CreateMenu( UNIT nFlags, UNIT nNewID,
                 STRING NewItem,
                 STRING NewDesc,
                 UNIT nLevel, UNIT Align )
{
  CMenu *MenuAux;
  MenuAux=MenuBase;
  while(MenuAux->NextMenu)
    MenuAux=MenuAux->NextMenu;
  MenuActivo=MenuAux;
  MenuAux=MenuBase;
  while(MenuAux->NextMenu) {
    if(MenuAux->GetMenuItemID()==nNewID) break;
    MenuAux=MenuAux->NextMenu;
  }
  if(MenuAux->GetMenuItemID()==nNewID) { beep();    return FALSE; }
  MenuAux=new CMenu;
  if(!MenuAux) { beep();    return FALSE; }
  MenuAux->Align=Align;
  MenuAux->SetMenuItemID(nNewID);
  MenuAux->SetMenuLevel(nLevel);
  MenuAux->SetMenuState(nFlags);
  MenuAux->SetMenuDescription(NewDesc);
  char FastKey=0;
  STRING CHKD;
  CHKD=NewItem;
  int q=0, c, get=FALSE;
  while(*CHKD) {
    if(*CHKD=='&') get=TRUE;
    else {
      if(get==TRUE) {
        if(nLevel==1) FastKey=To_Scan_Code(*CHKD,1);
        else FastKey=To_Scan_Code(*CHKD);
        get=FALSE;
      }
    }
    q++;
    CHKD++;
  }
  if(nLevel!=1) {
    for(c=q;c<9;c++,CHKD++)
      *CHKD=' ';
    *CHKD=0;
  }
  MenuAux->SetMenuString(NewItem);
  MenuAux->FastKey=FastKey;

  MenuAux->PrevMenu=MenuActivo;
  MenuActivo->NextMenu=MenuAux;
  MenuActivo=MenuAux;
  AdjustMenuUpTo(nNewID);
  return TRUE;
}
BOOL CDesk::DestroyMenu( UNIT nID, UNIT nFlags )
{
  CMenu *MenuAux;
  CMenu *Next;
  CMenu *Prev;
  MenuAux=MenuBase->NextMenu;
  if(!MenuAux) return FALSE;
  if(nFlags==BY_POSITION) {
    BOOL Pass=FALSE;
    int Cont=1;
    while(MenuAux->NextMenu) {
      if(Cont==nID) {
        Pass=TRUE;
        break;
      }
      MenuAux=MenuAux->NextMenu;
      Cont++;
    }
    if(Cont==nID) Pass=TRUE;
    if(Pass==FALSE) {
      return FALSE;
    }
    Prev=MenuAux->PrevMenu;
    Next=MenuAux->NextMenu;
    Prev->NextMenu=Next;
    Next->PrevMenu=Prev;
  }
  else {
    while(MenuAux->NextMenu) {
      if(MenuAux->GetMenuItemID()==nID) break;
      MenuAux=MenuAux->NextMenu;
    }
    if(MenuAux->GetMenuItemID()!=nID) { beep();    return FALSE; }
    Prev=MenuAux->PrevMenu;
    Next=MenuAux->NextMenu;
    Prev->NextMenu=Next;
    Next->PrevMenu=Prev;
  }
  delete MenuAux;
  MenuActivo=Next;
  if(!MenuActivo) MenuActivo=MenuBase;

  AdjustMenuUpTo(Next->GetMenuItemID());
  return TRUE;
}
// NOT DEBUGED YET:  (InsetMenu)
BOOL CDesk::InsertMenu( UNIT nPosition, UNIT nFlags,
                     UNIT nNewID, STRING NewItem, STRING NewDesc, UNIT nLevel )
{
  BOOL Continua=FALSE;
  CMenu *MenuAux;
  MenuAux=MenuBase->NextMenu;
  if(!MenuAux) return FALSE;
  if(nFlags==BY_POSITION) {
    BOOL Pass=FALSE;
    int Cont=1;
    while(MenuAux->NextMenu) {
      if(Cont==nPosition) {
        Pass=TRUE;
        break;
      }
      MenuAux=MenuAux->NextMenu;
      Cont++;
    }
    if(Pass==FALSE) return FALSE;
    Continua=TRUE;
  }
  if(Continua==FALSE) {
    while(MenuAux->NextMenu) {
      if(MenuAux->GetMenuItemID()==nPosition) break;
      MenuAux=MenuAux->NextMenu;
    }
    if(MenuAux->GetMenuItemID()!=nPosition) { beep();    return FALSE; }
  }
  CMenu *Prev=MenuAux->PrevMenu;
  CMenu *Next=MenuAux;
  MenuAux=MenuBase;
  while(MenuAux->NextMenu) {
    if(MenuAux->GetMenuItemID()==nNewID) break;
    MenuAux=MenuAux->NextMenu;
  }
  if(MenuAux->GetMenuItemID()==nNewID) { beep();    return FALSE; }
  MenuAux=new CMenu;
  if(!MenuAux) { beep();    return FALSE; }
  MenuAux->SetMenuItemID(nNewID);
  MenuAux->SetMenuLevel(nLevel);
  MenuAux->SetMenuString(NewItem);
  MenuAux->SetMenuDescription(NewDesc);
  MenuAux->SetMenuState(nFlags);
  Prev->NextMenu=MenuAux;
  Next->PrevMenu=MenuAux;
  MenuAux->NextMenu=Next;
  MenuAux->PrevMenu=Prev;
  MenuActivo=MenuAux;
  AdjustMenuUpTo(MenuAux->GetMenuItemID());
  return TRUE;
}
void CDesk::PaintMenu( void )
{
  CMenu *MenuAux=MenuBase->NextMenu;
  if(MenuAux) {
    MouseHide();
    int BGC=MenuAux->GetBGColor();
    //// Paint menu base
    for(int iXX=1;iXX<=80;iXX++) {
      print(iXX,1,' ', BGC, BGC);
      print(iXX,25,' ', BGC, BGC);
    }
    print(13,25,"F1", RED, BGC);
    print(16,25,"Ayuda", BLACK,BGC);
    print(23,25,"F5", RED, BGC);
    print(26,25,"Maximiza", BLACK,BGC);
    print(36,25,"Alt-X", RED, BGC);
    print(42,25,"Salir", BLACK,BGC);
    ////////////
    while(MenuAux->NextMenu) {
      if(MenuAux->GetMenuLevel()==1)
        MenuAux->PrintItem();
      MenuAux=MenuAux->NextMenu;
    }
    if(MenuAux->GetMenuLevel()==1)
      MenuAux->PrintItem();
    MouseShow();
  }
}
BOOL CDesk::AdjustMenuUpTo( UNIT nID )
{
  CMenu *MenuAux;
  CMenu *MenuAux2;
  MenuAux=MenuBase->NextMenu;
  if(!MenuAux) { return FALSE; }
  int Ancho;
  UNIT Level, OldLevel=1,Block=0;;
  char MenuName[NAME_LONG];
  // Poniendo nombre a los bloques (numerandolos):
  while(MenuAux->NextMenu) {
    if(MenuAux->GetMenuItemID()==nID) break;
    Level=MenuAux->GetMenuLevel();
    if(Level!=OldLevel) Block++;
    else { if(Level==1) Block++; }
    OldLevel=Level;
    MenuAux->iBlock=Block;
    MenuAux=MenuAux->NextMenu;
  }
  if(MenuAux->GetMenuItemID()!=nID) { beep(); return FALSE; }
  Level=MenuAux->GetMenuLevel();
  if(Level!=OldLevel) Block++;
  else { if(Level==1) Block++; }
  MenuAux->iBlock=Block;
  // Ajustando variables:
  MenuAux->GetMenuString(MenuName);
  Ancho=strlen(MenuName)+2;
  MenuAux->iAncho=Ancho;
  if(Level==1) MenuAux->iY=1;
  if(Level!=1) {
    // Buscando donde empieza el bloque del elemento desado (nID):
    MenuAux=MenuBase->NextMenu;
    while(MenuAux->NextMenu) {
      if(MenuAux->iBlock==Block) break;
      MenuAux=MenuAux->NextMenu;
    }
    MenuAux2=MenuAux;
    char ParentDesc[DESC_LONG];
    (MenuAux->PrevMenu)->GetMenuDescription(ParentDesc);
    // Buscando el elemento mas ancho del bloque:
    while(MenuAux->NextMenu) {
      if(MenuAux->iBlock!=Block) break;
      if(MenuAux->iAncho>Ancho) Ancho = MenuAux->iAncho;
      if(MenuAux->GetMenuState() == MF_SEPARATOR)
        MenuAux->SetMenuDescription(ParentDesc);
      MenuAux=MenuAux->NextMenu;
    }
    // Cambiando el ancho del bloque completo:
    int Y=3;
    while(MenuAux2->NextMenu) {
     if(MenuAux2->iBlock!=Block) break;
     MenuAux2->iY=Y++;
     MenuAux2->iAncho=Ancho;
     MenuAux2=MenuAux2->NextMenu;
    }
    // Cambiando el lugar en x de un item:
    if(MenuAux2->iBlock==Block) {
      MenuAux2->iAncho=Ancho;
      MenuAux2->iY=Y;
      MenuAux=MenuAux2;
    }
    else MenuAux=MenuAux2->PrevMenu;
  // Buscando la altura del menu:
    int q=3;
    while(MenuAux->iBlock==Block) {
      q++;
      MenuAux=MenuAux->PrevMenu;
    }
    MenuAux->iMenuAlto=q;
    UNIT Parent=MenuAux->GetMenuItemID();
    // Ajustando cual es el parent:
    MenuAux=MenuAux->NextMenu;
    while(MenuAux->iBlock==Block) {
     MenuAux->nParent=Parent;
     MenuAux=MenuAux->NextMenu;
    }
  }
  // Ajustando los valores de X:
  int BaseX=2, OldBaseAncho=0, BaseX1, BaseX2, BaseRX=80;
  MenuAux=MenuBase->NextMenu;
  while(MenuAux->NextMenu) {
    Level=MenuAux->GetMenuLevel();
    if(Level==1&&MenuAux->Align==RIGHT)
      BaseRX-=MenuAux->iAncho;
    MenuAux=MenuAux->NextMenu;
  }
  Level=MenuAux->GetMenuLevel();
  if(Level==1&&MenuAux->Align==RIGHT)
    BaseRX-=MenuAux->iAncho;
  MenuAux=MenuBase->NextMenu;
  while(MenuAux->NextMenu) {
    Level=MenuAux->GetMenuLevel();
    if(Level==1&&MenuAux->iBlock>1&&MenuAux->Align==LEFT) BaseX+=OldBaseAncho;
    if(Level==1) {
      if(MenuAux->Align==LEFT) {
        OldBaseAncho=MenuAux->iAncho;
        if(BaseX+OldBaseAncho>80) beep();
        BaseX1=BaseX;
        MenuAux->iX=BaseX1;
      }
      else {
        BaseX1=BaseRX;
        MenuAux->iX=BaseX1;
        BaseX1=BaseRX+MenuAux->iAncho;
        BaseRX+=MenuAux->iAncho;
      }
    }
    else {
      BaseX2=BaseX1+1;
      if((BaseX2+MenuAux->iAncho+4)>80) BaseX2=80-MenuAux->iAncho-3;
      MenuAux->iX=BaseX2;
    }
    MenuAux=MenuAux->NextMenu;
  }
  Level=MenuAux->GetMenuLevel();
  if(Level==1&&MenuAux->iBlock>1&&MenuAux->Align==LEFT) BaseX+=OldBaseAncho;
  if(Level==1) {
    if(MenuAux->Align==LEFT) {
      OldBaseAncho=MenuAux->iAncho;
      if(BaseX+OldBaseAncho>80) beep();
      BaseX1=BaseX;
      MenuAux->iX=BaseX1;
    }
    else {
      BaseX1=BaseRX;
      MenuAux->iX=BaseX1;
      BaseX1=BaseRX+MenuAux->iAncho;
      BaseRX+=MenuAux->iAncho;
    }
  }
  else {
    BaseX2=BaseX1+1;
    if((BaseX2+MenuAux->iAncho+4)>80) BaseX2=80-MenuAux->iAncho-3;
    MenuAux->iX=BaseX2;
  }
  return TRUE;
}
CMenu* CDesk::IsMenuHere( int x, int y )
{
  CMenu *MenuAux;
  MenuAux=MenuBase;
  while(MenuAux->NextMenu) {
    if(MenuAux->IsMenuHere(x,y)) break;
    MenuAux=MenuAux->NextMenu;
  }
  if(MenuAux->IsMenuHere(x,y)) return MenuAux;
  return NULL;
}
BOOL CDesk::MoveMenu( char Where )
{
  CMenu *MenuAux;
  switch(Where) {
    case 77:   // Derecha
      MenuAux=MenuParent->NextMenu;
      if(!MenuAux) return FALSE;
      while(MenuAux->NextMenu) {
        if(MenuAux->GetMenuLevel()==1) break;
        MenuAux=MenuAux->NextMenu;
      }
      if(MenuAux->GetMenuLevel()!=1) {
        MenuAux=MenuBase;
        while(MenuAux->NextMenu) {
          if(MenuAux->GetMenuLevel()==1) break;
          MenuAux=MenuAux->NextMenu;
        }
      }
      if(MenuAux->GetMenuLevel()!=1) return FALSE;
      if(ParentShow(MenuAux)) return FALSE;
      OldParent=ParentMenuItem;
      if((MenuAux->NextMenu)->nParent==ParentMenuItem) {
        MenuActive=MenuAux->NextMenu;
        ActiveMenuItem=MenuActive->GetMenuItemID();
        OldActive=ActiveMenuItem;
        MenuActive->TurnMenuItem(ON);
        MouseShow();
      }
      break;
    case 75:   // Izquierda
      MenuAux=MenuParent->PrevMenu;
      if(!MenuAux) return FALSE;
      if(!MenuAux->PrevMenu) {
        while(MenuAux->NextMenu) {
          MenuAux=MenuAux->NextMenu;
        }
      }
      while(MenuAux->PrevMenu) {
        if(MenuAux->GetMenuLevel()==1) break;
        MenuAux=MenuAux->PrevMenu;
      }
      if(MenuAux->GetMenuLevel()!=1) return FALSE;
      if(ParentShow(MenuAux)) return FALSE;
      OldParent=ParentMenuItem;
      if((MenuAux->NextMenu)->nParent==ParentMenuItem) {
        MenuActive=MenuAux->NextMenu;
        ActiveMenuItem=MenuActive->GetMenuItemID();
        OldActive=ActiveMenuItem;
        MenuActive->TurnMenuItem(ON);
        MouseShow();
      }
      break;
    case 72:   // Arriba
      if(!MenuActive) return FALSE;
      MenuAux=MenuActive->PrevMenu;
      while(MenuAux->PrevMenu) {
        if(MenuAux->GetMenuState() != MF_SEPARATOR) break;
        MenuAux=MenuAux->PrevMenu;
      }
      if(MenuAux->nParent!=ParentMenuItem) {
        MenuAux=MenuParent->NextMenu;
        while(MenuAux->NextMenu) {
          if(MenuAux->nParent!=ParentMenuItem) break;
          MenuAux=MenuAux->NextMenu;
        }
        if(MenuAux->nParent!=ParentMenuItem) MenuAux=MenuAux->PrevMenu;
        while(MenuAux->PrevMenu) {
          if(MenuAux->GetMenuState() != MF_SEPARATOR) break;
          MenuAux=MenuAux->PrevMenu;
        }
      }
      if(MenuAux->nParent!=ParentMenuItem) return TRUE;
      ActiveMenuItem=MenuAux->GetMenuItemID();
      if(ActiveMenuItem==OldActive) return TRUE;
      OldActive=ActiveMenuItem;
      MenuActive->TurnMenuItem(OFF);
      MenuActive=MenuAux;
      MenuActive->TurnMenuItem(ON);
      MouseShow();
      break;
    case 80:   // Abajo
      if(!MenuActive) return FALSE;
      MenuAux=MenuActive->NextMenu;
      while(MenuAux->NextMenu) {
        if(MenuAux->GetMenuState() != MF_SEPARATOR) break;
        MenuAux=MenuAux->NextMenu;
      }
      if(MenuAux->nParent!=ParentMenuItem)
        MenuAux=MenuParent->NextMenu;

      ActiveMenuItem=MenuAux->GetMenuItemID();
      if(ActiveMenuItem==OldActive) return TRUE;
      OldActive=ActiveMenuItem;
      MenuActive->TurnMenuItem(OFF);
      MenuActive=MenuAux;
      MenuActive->TurnMenuItem(ON);
      MouseShow();
      break;
  }
  return TRUE;
}
BOOL CDesk::ParentShow( CMenu *MenuAux )
{
  ParentMenuItem=MenuAux->GetMenuItemID();
  if(ParentMenuItem==OldParent) return FALSE;
  MenuActive->TurnMenuItem(OFF);
  ActiveMenuItem=0;
  OldActive=0;
  MenuActive=NULL;
  if(OldParent)
    MenuParent->TurnMenuItem(OFF);
  MenuParent=MenuAux;
  MenuParent->TurnMenuItem(ON);
  if(!MenuParent->iMenuAlto&&!WndActiva->FirstMenu) {
    WndActiva->ShowWindow(SW_HIDE);
    WndActiva->FirstMenu=TRUE;
  }
  if(MenuParent->iMenuAlto) {
//    int x=MenuParent->iX-1;
    int x=(MenuParent->NextMenu)->iX-2;
    int w=(MenuParent->NextMenu)->iAncho+6;
    int h=MenuParent->iMenuAlto;
    if(WndActiva->FirstMenu==TRUE) {
      if(!WndActiva->MoveWindow(x,2,w,h,FALSE)) {
        beep();
        return TRUE;
      }
      else {
        WndActiva->ShowWindow(SW_SHOW);
        WndActiva->FirstMenu=FALSE;
      }
    }
    else {
      WndActiva->MoveWindow(x,2,w,h);
    }
    MnuWnd=TRUE;
    MenuAux=MenuBase;
    while(MenuAux->NextMenu) {
      if(MenuAux->nParent==ParentMenuItem)
        MenuAux->PrintItem();
      MenuAux=MenuAux->NextMenu;
    }
    if(MenuAux->nParent==ParentMenuItem)
      MenuAux->PrintItem();
  }
  MouseShow();
  return FALSE;
}

BOOL CDesk::MenuSearchStuff( int x, int y )
{
  BOOL Cont=FALSE;
  CMenu *MenuAux;
  if(y==1) {
    MenuAux = IsMenuHere(x,1);
    if(!MenuAux) {
      MenuParent->TurnMenuItem(OFF);
      if(!WndActiva->FirstMenu) {
        WndActiva->ShowWindow(SW_HIDE);
        WndActiva->FirstMenu=TRUE;
      }
      for(int iXX=12;iXX<=80;iXX++)
        print(iXX,25,' ', MenuBase->GetFGColor(), MenuBase->GetBGColor());
      MouseShow();
      ParentMenuItem=0;
      OldParent=0;
      return FALSE;
    }
    if(ParentShow(MenuAux)) return 0;
  }
  else
    if(OnMenu) {
      MenuAux=MenuBase;
      Cont=FALSE;
      BOOL HayMenu=FALSE;
      while(MenuAux->NextMenu) {
        if(MenuAux->nParent==ParentMenuItem) {
          if(MenuAux->IsMenuHere(x,y)) {
            Cont=TRUE;
            break;
          }
          HayMenu=TRUE;
        }
        MenuAux=MenuAux->NextMenu;
      }
      if(MenuAux->nParent==ParentMenuItem) {
          if(MenuAux->IsMenuHere(x,y))
            Cont=TRUE;
          HayMenu=TRUE;
      }
      ActiveMenuItem=MenuAux->GetMenuItemID();
      if(!Cont) {
        if(OldActive)
          MenuParent->PrintItem();
        MenuActive->TurnMenuItem(OFF);
        if(HayMenu==FALSE&&OldParent) {
          MenuParent->TurnMenuItem(OFF);
          for(int iXX=12;iXX<=80;iXX++)
            print(iXX,25,' ', MenuBase->GetFGColor(), MenuBase->GetBGColor());
          ParentMenuItem=0;
          OldParent=0;
        }
        MouseShow();
        OldActive=0;
        ActiveMenuItem=0;
        MenuActive=NULL;
        return FALSE;
      }
      if(ActiveMenuItem==OldActive) return FALSE;
      MouseHide();
      if(OldActive) {
        if(MnuWnd)
          MenuActive->TurnMenuItem(OFF);
        ActiveMenuItem=0;
        MenuActive=NULL;
      }
      MenuActive=MenuAux;
      MenuActive->TurnMenuItem(ON);
      MouseShow();
    }
    OldParent=ParentMenuItem;
    OldActive=ActiveMenuItem;
    return ActiveMenuItem;
}
void CMenu::PrintItem( void )
{
  STRING sName = Name;
  int x=iX;
  int y=iY;
  int ancho=iAncho+iX;
  int BC,FC,FGCa,FGCb;
  BC=BGColor;
  if(_nState==MF_SEPARATOR) {
    print(iX-1,y,'Ã',FGColor,BGColor);
    for(int C=iX;C<ancho;C++)
      print(C,y,'Ä',FGColor,BGColor);
    print(ancho,y,'´',FGColor,BGColor);
  }
  else {
    if(_nState==MF_ENABLED) {
      FGCa=FGColor;
      FGCb=FGColorSecond;
      if(Enabled==TRUE) BC=BGColorSecond;
    }
    if(_nState==MF_GRAYED) {
      FGCa=DARKGRAY;
      FGCb=DARKGRAY;
      if(Enabled==TRUE) BC=BLACK;
    }
    FC=FGCa;
    print(x++, y, ' ', FC, BC);
    while(*sName) {
      if(*sName=='&') FC=FGCb;
      else {
        print(x++, y, sName, FC, BC);
        if(*sName!='&') FC=FGCa;
      }
      sName++;
    }
    while(x<ancho){
      print(x, y, ' ', FC, BC);
      x++;
      }
  }
  if(Enabled) {
    print(11,25,'³', FGColor, BGColor);
    for(int iXX=12;iXX<=80;iXX++)
      print(iXX,25,' ', BGColor, BGColor);
    print(13,25,Description,FGColor,BGColor);
  }
}
BOOL CMenu::TurnMenuItem( BOOL On ) {
  if(Enabled!=On) {
    Enabled=On;
    MouseHide();
    PrintItem();
  }
  return Enabled;
}
UNIT CMenu::IsMenuHere( int x, int y )
{
  if(y==iY&&x>=iX&&x<iX+iAncho) return _nID;
  return 0;
}
int strcmp( STRING strA, STRING strB, int largo=0 )
{
  STRING a=strA;
  STRING b=strB;
  int q=0;
  while(*a) {
    if(*a!=*b) return TRUE;
    if(largo) {
      q++;
      if(q>=largo) break;
    }
    a++;
    b++;
  }
  if(*a!=*b) return TRUE;
  return FALSE;
}
BOOL CDesk::MenuAccion ( UNIT ID )
{
if(ID) {
 MouseHide();
 int C;
 switch(ID) {
   case 4:
   case 9: return FALSE;
   case 2:  while(Destroy());
            clrscr();
            PaintMenu();
            MouseHide();
            waitretrace();
            for(int iYY=2;iYY<25;iYY++)
              for(int iXX=1;iXX<=80;iXX++)
                print(iXX,iYY,'±', LIGHTGRAY, BLUE);
/*            MenuAccion(26);
            MenuAccion(24); */
            MemOld=100;
            break;
   case 24: MenuAccion(38);
/*            MouseHide();
            WndActiva->PaintWindow(); */
            break;
   case 26: MenuAccion(61);
/*            MouseHide();
            WndActiva->PaintWindow(); */
            break;
   case 29: if(OnDlg==FALSE) {
              MouseHide();
              Create("Acerca de...",WS_FATFRAME+WS_SHADOWED+WS_GRAY,50,20,6,40,12);
              print(3,2,"Instituto Tecnol¢gico de Morelia",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(9,3,"Estructuras de datos",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(7,4,"Arboles binarios y listas",RED,LIGHTGRAY,WndActiva->Contenido);
              print(6,5,"Equipo No. 14:",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
              print(7,6,"Germ n M‚ndez Bravo",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(7,7,"Alfredo Gonz lez P‚rez",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(7,8,"Julio C‚sar Aguirre Mor n",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(3,10,"GMBSoft(C)    Copyright(C) 1992-98.",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
              print(45,3,"ÜÛÛÛÛÛÜ ÜÛÛÛÛÛÛÜ ÛÛÛÛÛÛÜ",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(45,4,"ÛÛ  ÜÜÜ ÛÛ ÛÛ ÛÛ ÛÛÜÜÜÛß",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(45,5,"ÛÛ   ÛÛ ÛÛ ÛÛ ÛÛ ÛÛßßßÛÛ",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(45,6,"ßÛÛÛÛÛß ÛÛ ÛÛ ÛÛ ÛÛÛÛÛÛß",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(45,7,"      ÜÜ          Ü  (C)",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(45,8,"     ßÜ  ÜßÜ Üßß ÜÛÜ    ",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(45,9,"     ÜÜß ßÜß Ûß   ßÜ    ",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(45,10,"             ß         ",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(46,11,"Copyright(C) 1992-1998",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(4,13,"Zona escondida de la ventana :)",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(4,15,"Programa de estructuras de datros en el segundo",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(4,16,"semestre de ls carrera de Ing. en Sistemas Computacionales",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(4,18,"Programa terminado el dia 13 de Diciciembre de 1998",RED,LIGHTGRAY,WndActiva->Contenido);
              print(4,19,"German Mendez Bravo. Todos los derechos reservados (C) 1998.",RED,LIGHTGRAY,WndActiva->Contenido);
              print(4,20,"Copyright(C) 1998.",RED,LIGHTGRAY,WndActiva->Contenido);
              WndActiva->PaintWindow();
              MouseShow();
              OnDlg=TRUE;
            }
            break;
   case 21: Destroy();
            break;
   case 22: while(Destroy());
            break;
   case 8: C=consulta_cliente();
            if(C) {
              MenuAccion(38);
              MenuAccion(61);
            }
           break;
   case 31: C=borrar_por_numero();
            if(C) {
              MenuAccion(38);
              MenuAccion(61);
            }
            break;
   case 32: borrar_por_cliente();
            break;
   case 14: buscar_por_numero();
            break;
   case 15: buscar_por_cliente();
            break;
   case 19: Cascade();
            break;
   case 33: C=crea_factura();
            if(C) {
              MenuAccion(38);
              MenuAccion(61);
            }
            break;
   case 6: if(crea_cliente())
             MenuAccion(38);
           break;
   case 38: MenuAccion(30);
            arbol.show(WndActiva->Contenido);
            MouseHide();
            WndActiva->PaintWindow();
            break;
   case 61: MenuAccion(40);
            arbol.show_facturas(WndActiva->Contenido);
            MouseHide();
            WndActiva->PaintWindow();
            break;
   case 18:
            if(WndActiva->IsZoomed()==TRUE)
              WndActiva->ShowWindow(SW_RESTORE);
            else
              WndActiva->ShowWindow(SW_MAXIMIZE);
            break;
   case 30:
            Create("Clientes",WS_STANDAR,1,1,1,80,11);
            break;
   case 40:
            Create("Facturas",WS_STANDAR,2,1,23,80,12);
            break;
  default: beep();
  }
  MouseShow();
}
return TRUE;
}
