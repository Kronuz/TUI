#include "ventanas.h"
#include <iostream.h>
#include <stdlib.h>
#include <conio.h>
#include <alloc.h>
char* dectostr(int num) {
  char nums[20];
  itoa(num,nums,10);
  return nums;
}
void draw_mensaje(int Q, unsigned char far *screen) {
  if(!Q) {
    print(1,2,"En una cola de prioridad se  deben insertar  elementos de la misma manera que  ",BLUE,CYAN,screen);
    print(1,3,"se insertan en una cola normal. La diferencia que tiene una cola de prioridad  ",BLUE,CYAN,screen);
    print(1,4,"con respecto a  una cola comun  y  corriente es  que en una cola manejada por  ",BLUE,CYAN,screen);
    print(1,5,"prioridades,  al extraer un elemento,  se  obtiene  el  elemento con el nivel  ",BLUE,CYAN,screen);
    print(1,6,"mas alto.",BLUE,CYAN,screen);
  }
  else {
    print(1,2,"En el caso que planteamos, existen cinco cajas (o colas) en cada cola se pueden",WHITE,CYAN,screen);
    print(1,3,"insertar y eliminar elementos de hasta tres prioridades distintas: 1, 2 o 3    ",WHITE,CYAN,screen);
    print(1,4,"siendo 3 el de prioridad mas alta, y por lo consiguiente el primero en salir.  ",WHITE,CYAN,screen);
    print(1,5,"En los menus existen las opciones necesarias para el manejo de las colas.      ",WHITE,CYAN,screen);
    print(1,6,"         ",BLUE,CYAN,screen);
  }
}
void lista::draw(int c=0,unsigned char far *screen)
{
  int x=0;
  if(c) {
    lugar=c*8-1;
    print(lugar-1,1+x,"CAJA:",WHITE,BLUE,screen);
    print(lugar,2+x,'(',WHITE,BLUE,screen);
    print(lugar+1,2+x,dectostr(c),LIGHTCYAN,BLUE,screen);
    print(lugar+2,2+x,')',WHITE,BLUE,screen);
  }
  nodo *aux=base;
  for(int y=3+x;y<25;y++) {
    if(aux) {
      print(lugar,y,'[',LIGHTGREEN,BLUE,screen);
      print(lugar+1,y,dectostr(aux->nivel),YELLOW,BLUE,screen);
      print(lugar+2,y,']',LIGHTGREEN,BLUE,screen);
      aux=aux->next;
    }
    else print(lugar,y,"   ",WHITE,BLUE,screen);
  }
}
void lista::push(int nivel)
{
  nodo *aux=new nodo;
  if(aux) {
    if(actual==0) {
     base=aux;
     base->next=0;
     base->prev=0;
    }
    else {
      actual->next=aux;
      aux->prev=actual;
    }
    actual=aux;
    actual->next=0;
    actual->nivel=nivel;
  }
}
void lista::vacia()
{
  nodo *aux=base;
  nodo *aux2;
  while(aux) {
    aux2=aux;
    aux=aux->next;
    delete aux2;
  }
  base=0;
  actual=0;
}
void lista::pop()
{
  int maxlev=0;
  nodo *aux=base;
  while(aux) {
    if(aux->nivel>maxlev) maxlev=aux->nivel;
    aux=aux->next;
  }
  if(maxlev!=0) {
    aux=base;
    while(aux) {
      if(aux->nivel==maxlev) break;
      aux=aux->next;
    }
    if(aux) {
      if(aux->prev) aux->prev->next=aux->next;
      else base = aux->next;
      if(aux->next) aux->next->prev=aux->prev;
      else actual=aux->prev;
      delete aux;
    }
  }
  else beep();
}
lista::lista()
{
  actual=0;
  base=0;
}
lista::~lista()
{
  nodo *aux=base;
  nodo *aux2;
  while(aux) {
    aux2=aux;
    aux=aux->next;
    delete aux2;
  }
}

int pila[MAXMEM];
int tope;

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
/*  gotoxy(1,2);
  cout<<endl<<"Name:"<<_name;
  cout<<endl<<BLK;
  cout<<endl<<" 1: "<<Valor1;
  cout<<endl<<" 2: "<<Valor2;
  cout<<endl<<" 3: "<<Valor3;
  cout<<endl<<" 4: "<<Valor4;
  cout<<endl<<" 5: "<<Valor5;
  cout<<endl<<" 6: "<<Valor6;
  cout<<endl<<" 7: "<<Valor7;
  cout<<endl<<" 8: "<<Valor8;
  cout<<endl<<" 9: "<<Valor9;
  cout<<endl<<"10: "<<Valor10;
  beep();
  getch();  /**/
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
               if(WndAux->GetWindowID()==2)
                 draw_mensaje(TRUE, WndAux->Contenido);
               else
                 if(WndActiva->GetWindowID()==2)
                   draw_mensaje(FALSE, WndActiva->Contenido);

      BringWindowToTop(nID);
      return FALSE;
    }
    WndAux=WndAux->NextWnd;
  }
  if(WndAux->GetWindowID()==nID) {
               if(WndAux->GetWindowID()==2)
                 draw_mensaje(TRUE, WndAux->Contenido);
               else
                 if(WndActiva->GetWindowID()==2)
                   draw_mensaje(FALSE, WndActiva->Contenido);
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
/*      _nState&=(~WI_ZOOMED);
      _nState|=WI_ICONIC; */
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
/*      _nState&=(~WI_ICONIC);
      _nState|=WI_ZOOMED; */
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
      maximo=iAncho-AcX-PlusX-PlusShadowX;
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
  int XOld, YOld, AnchoOld, AltoOld;
  CWnd *WndAux;
  char memo[5];
  MouseActualiza();
  if(Accion&&OnMenu==FALSE) {
    if(MouseX>MAX_X) MouseX=MAX_X;
    if(MouseY>MAX_Y) MouseY=MAX_Y;
    if(MouseX<MIN_X) MouseX=MIN_X;
    if(MouseY<MIN_Y) MouseY=MIN_Y;
  }
  if(LB==TRUE) {
     if(OnMenu==FALSE) {
       if(MouseY==1) {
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
               if(WndAux->GetWindowID()==2)
                 draw_mensaje(TRUE, WndAux->Contenido);
               else
                 if(WndActiva->GetWindowID()==2)
                   draw_mensaje(FALSE, WndActiva->Contenido);
               BringWindowToTop(WndAux->GetWindowID());
             }
             if(Accion==IH_TOACTIVE_MOVE) {
               if(OnDlg==TRUE) {
                 OnDlg=FALSE;
                 Destroy();
               }
               LBONLOCK=TRUE;
               if(WndAux->GetWindowID()==2)
                 draw_mensaje(TRUE, WndAux->Contenido);
               else
                 if(WndActiva->GetWindowID()==2)
                   draw_mensaje(FALSE, WndActiva->Contenido);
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
/*  if(MemOld!=Mem) {
    MemOld=Mem;
    itoa(MAXMEM-Mem-1,memo,10);
    print(2,25,"Mem:      ",BLACK,LIGHTGRAY);
    print(7,25,memo,BLACK,LIGHTGRAY);
  }*/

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
                   Destroy();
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
    for(int iXX=1;iXX<=80;iXX++) {
      print(iXX,1,' ', BGC, BGC);
      print(iXX,25,' ', BGC, BGC);
    }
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
    print(10,25,'³', FGColor, BGColor);
    for(int iXX=12;iXX<=80;iXX++)
      print(iXX,25,' ', BGColor, BGColor);
    print(12,25,Description,FGColor,BGColor);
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
 Nodo *NAux;
 switch(ID) {
   case 4:
   case 9: return FALSE;
   case 2:  while(Destroy());
            clrscr();
            PaintMenu();
            MouseHide();
            for(int iYY=2;iYY<25;iYY++)
              for(int iXX=1;iXX<=80;iXX++)
                print(iXX,iYY,'±', LIGHTGRAY, BLUE);
            MenuAccion(25);
            MenuAccion(24);
            MemOld=100;
            break;
   case 24: MenuAccion(30);
            MouseHide();
            WndActiva->PaintWindow();
            break;
   case 25: Create("Mensajes",WS_STANDAR+WS_CYAN,2,1,16,80,9);
            draw_mensaje(TRUE, WndActiva->Contenido);
            MouseHide();
            WndActiva->PaintWindow();
            break;
   case 29: if(OnDlg==FALSE) {
              MouseHide();
              Create("Acerca de...",WS_FATFRAME+WS_SHADOWED+WS_GRAY,50,20,6,40,12);
              print(3,2,"Instituto Tecnol¢gico de Morelia",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(9,3,"Estructuras de datos",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(10,4,"Colas por prioridad",RED,LIGHTGRAY,WndActiva->Contenido);
              print(6,5,"Equipo No. 14:",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
              print(7,6,"Germ n M‚ndez Bravo",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(7,7,"Alfredo Gonz lez P‚rez",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(7,8,"Julio C‚sar Aguirre Mor n",BLACK,LIGHTGRAY,WndActiva->Contenido);
              print(3,10,"GMBSoft(C)    Copyright(C) 1992-98.",DARKGRAY,LIGHTGRAY,WndActiva->Contenido);
              WndActiva->PaintWindow();
              MouseShow();
              OnDlg=TRUE;
            }
            break;
   case 21: Destroy();
            break;
   case 22: while(Destroy());
            break;
   case 19: Cascade();
            break;
   case 18:
            if(WndActiva->IsZoomed()==TRUE)
              WndActiva->ShowWindow(SW_RESTORE);
            else
              WndActiva->ShowWindow(SW_MAXIMIZE);
            break;
   case 30:
            if(WndActiva->GetWindowID()==2)
              draw_mensaje(FALSE, WndActiva->Contenido);
            MouseHide();
            WndActiva->PaintWindow();
            Create("Cajas",WS_STANDAR,1,1,1,80,14);
            for(int c=0;c<5;c++)
              caja[c].draw(c+1,WndActiva->Contenido);
            break;
   case  6: MenuAccion(30);
            caja[0].push(1);
            caja[0].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case  7: MenuAccion(30);
            caja[0].push(2);
            caja[0].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case  8: MenuAccion(30);
            caja[0].push(3);
            caja[0].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 12: MenuAccion(30);
            caja[0].pop();
            caja[0].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 14: MenuAccion(30);
            caja[1].push(1);
            caja[1].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 15: MenuAccion(30);
            caja[1].push(2);
            caja[1].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 31: MenuAccion(30);
            caja[1].push(3);
            caja[1].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 32: MenuAccion(30);
            caja[1].pop();
            caja[1].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 34: MenuAccion(30);
            caja[2].push(1);
            caja[2].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 35: MenuAccion(30);
            caja[2].push(2);
            caja[2].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 36: MenuAccion(30);
            caja[2].push(3);
            caja[2].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 38: MenuAccion(30);
            caja[2].pop();
            caja[2].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 40: MenuAccion(30);
            caja[3].push(1);
            caja[3].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 41: MenuAccion(30);
            caja[3].push(2);
            caja[3].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 42: MenuAccion(30);
            caja[3].push(3);
            caja[3].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 44: MenuAccion(30);
            caja[3].pop();
            caja[3].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 46: MenuAccion(30);
            caja[4].push(1);
            caja[4].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 47: MenuAccion(30);
            caja[4].push(2);
            caja[4].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 48: MenuAccion(30);
            caja[4].push(3);
            caja[4].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 50: MenuAccion(30);
            caja[4].pop();
            caja[4].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 53: MenuAccion(30);
            int num=rand()%5;
            caja[num].push(rand()%3+1);
            caja[num].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 54: for(c=0;c<5;c++)
              MenuAccion(53);
            break;
   case 55: MenuAccion(54);
            MenuAccion(54);
            break;
   case 56: MenuAccion(55);
            MenuAccion(55);
            break;
   case 60: MenuAccion(30);
            caja[0].vacia();
            caja[0].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 61: MenuAccion(30);
            caja[1].vacia();
            caja[1].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 62: MenuAccion(30);
            caja[2].vacia();
            caja[2].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 63: MenuAccion(30);
            caja[3].vacia();
            caja[3].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 64: MenuAccion(30);
            caja[4].vacia();
            caja[4].draw(0,WndActiva->Contenido);
            MouseHide();
            WndActiva->Display();
            break;
   case 65: MenuAccion(60);
            MenuAccion(61);
            MenuAccion(62);
            MenuAccion(63);
            MenuAccion(64);
            break;

  default: beep();
  }
  MouseShow();
}
return TRUE;
}
