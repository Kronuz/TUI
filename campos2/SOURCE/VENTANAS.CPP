#include "ventanas.h"
#include <iostream.h>
#include <stdlib.h>
#include <conio.h>
#include <alloc.h>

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
      _nState|=WI_ICONIC;*/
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
              if(WndActiva->GetWindowID()==3) MenuAccion(11);
              if(WndActiva->GetWindowID()==4) MenuAccion(12);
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
  if(MemOld!=Mem) {
    MemOld=Mem;
    itoa(MAXMEM-Mem-1,memo,10);
    print(2,25,"Mem:      ",BLACK,LIGHTGRAY);
    print(7,25,memo,BLACK,LIGHTGRAY);
  }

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
         case 60: MenuAccion(15);
                  break;
         case 61: MenuAccion(6);
                  break;
         case 62: MenuAccion(7);
                  break;
         case 65: MenuAccion(14);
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
        FastKey=To_Scan_Code(*CHKD);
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
            MenuAccion(27);
            MenuAccion(26);
            MenuAccion(25);
            MenuAccion(24);
            MemOld=100;
            break;
   case 24: MenuAccion(30);
            MouseHide();
            WndActiva->PaintWindow();
            MouseShow();
            break;
   case 25: Create("Mensajes",WS_STANDAR+WS_CYAN,2,1,16,34,9);
            break;
   case 26: MenuAccion(11);
            MouseHide();
            WndActiva->PaintWindow();
            MouseShow();
            break;
   case 27: MenuAccion(12);
            MouseHide();
            WndActiva->PaintWindow();
            MouseShow();
            break;
   case 29: if(OnDlg==FALSE) {
              MouseHide();
              Create("Acerca de...",WS_FATFRAME+WS_SHADOWED+WS_GRAY,50,20,6,40,12);
              print(3,2,"Instituto Tecnol¢gico de Morelia",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(9,3,"Estructuras de datos",BLUE,LIGHTGRAY,WndActiva->Contenido);
              print(11,4,"Campos Est ticos",RED,LIGHTGRAY,WndActiva->Contenido);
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
   case 6: if(OnDlg==TRUE) {
           Destroy();
           OnDlg=FALSE;
           }
           int x,y,ix,iy;
           Create("Nuevo dato (ESC aborta)",WS_NOCLOSEBOX+WS_DLGFRAME+WS_GRAY+WS_CAPTION,50,20,6,41,12);
           print(2,2,"Escriba el tipo del campo:",BLACK,LIGHTGRAY,WndActiva->Contenido);
           print(2,3,"                                     ",WHITE,BLUE,WndActiva->Contenido);
           WndActiva->PaintWindow();
           MouseShow();
           x=WndActiva->iX+3;
           y=WndActiva->iY+3;
           ix=x;
           iy=y;
           gotoxy(x,y);
           BOOL mal;
           BOOL W=TRUE;
           BOOL QUIT=FALSE;
           BOOL LBON=FALSE;
           int AOpen=0;
           int AClose=0;
           int arreglo=0;
           int largo=0, Campo=0, lnum=0;
           int largo2=0;
           unsigned int size=1;
           char numero[5];
           numero[0]=0;
           char tipo[30];
           char cnombre[30];
//////////////////////////////////
           unsigned char *Valor1;
           char *Valor2;
           unsigned int *Valor3;
           int *Valor4;
           short int *Valor5;
           unsigned long *Valor6;
           long *Valor7;
           float *Valor8;
           double *Valor9;
           long double *Valor10;

//////////////////////////////////
           char m;
           while(W) {
             MouseActualiza();
             if(LB==TRUE&&!LBON) {
               LBON=TRUE;
               if(!WndActiva->IsHere(MouseX,MouseY)) {
                 QUIT=TRUE;
                 W=FALSE;
               }
             }
             else {
               LBON=FALSE;
               if(kbhit()) {
                 m=getch();
                 if(m>=65&&m<=90) m+=32;
                 if((m>=97&&m<=122)||m==' '||m=='['||m==']'||(m>=48&&m<=57)) {
                   if(largo<30) {
                     MouseHide();
                     if(m>=48&&m<=57)
                       if(AOpen>AClose&&AOpen==1)
                         numero[lnum++]=m;
                     if(m==']') {
                       AClose++;
                     }
                     if(m=='['&&largo>0) {
                       AOpen++;
                       if(tipo[largo-1]!=' '&&tipo[largo-1]!='[') {
                         cnombre[largo2++]=' ';
                         tipo[largo++]=' ';
                         print(x++,y,' ');
                       }
                     }
                     if(m>=97&&m<=122&&AOpen>AClose) arreglo=10;
                     if(AOpen==AClose||m=='[') {
                       tipo[largo]=m;
                       largo++;
                     }
                     cnombre[largo2]=m;
                     largo2++;
                     print(x++,y,m);
                     gotoxy(x,y);
                     MouseShow();
                   }
                   else beep();
                 }
                 if(m==8) {
                   if(largo||lnum) {
                     if(AOpen>AClose&&lnum) {
                       lnum--;
                       numero[lnum]=0;
                     }
                     else {
                       largo--;
                       if(tipo[largo]==']') AClose--;
                       if(tipo[largo]=='[') AOpen--;
                       tipo[largo]=0;
                     }
                     largo2--;
                     MouseHide();
                     gotoxy(x--,y);
                     print(x,y,' ');
                     gotoxy(x,y);
                     MouseShow();
                   }
                   else beep();
                 }
                 if(m==27) {
                   QUIT=TRUE;
                   W=FALSE;
                 }
                 if(m==13) {
                   tipo[largo++]=' ';
                   tipo[largo]=0;
                   cnombre[largo2]=0;
                   numero[lnum]=0;
                   if(AOpen>1||AClose>1) arreglo=10;
                   if(AOpen==AClose&&AOpen==1) size=atoi(numero);
                   int mul;
                   mal=TRUE;
                   Campo=0;
                   if(strcmp(tipo,"unsigned char ")) { if(!Campo) {mal=TRUE; mul=1; }}
                   else { Campo=1; mal=FALSE; }
                   if(strcmp(tipo,"char ")) { if(!Campo) {mal=TRUE; mul=1; }}
                   else { Campo=2; mal=FALSE;  }
                   if(strcmp(tipo,"unsigned int ")) { if(!Campo) {mal=TRUE; mul=2;}}
                   else { Campo=3; mal=FALSE; }
                   if(strcmp(tipo,"int ")) { if(!Campo) {mal=TRUE; mul=2; }}
                   else { Campo=4; mal=FALSE; }
                   if(strcmp(tipo,"short int ")) { if(!Campo) {mal=TRUE; mul=2; }}
                   else { Campo=5; mal=FALSE; }
                   if(strcmp(tipo,"unsigned long ")) { if(!Campo) {mal=TRUE; mul=4; }}
                   else { Campo=6; mal=FALSE; }
                   if(strcmp(tipo,"long ")) { if(!Campo) {mal=TRUE; mul=4; }}
                   else { Campo=7; mal=FALSE; }
                   if(strcmp(tipo,"float ")) { if(!Campo) {mal=TRUE; mul=4; }}
                   else { Campo=8; mal=FALSE; }
                   if(strcmp(tipo,"double ")) { if(!Campo) {mal=TRUE; mul=8; }}
                   else { Campo=9; mal=FALSE; }
                   if(strcmp(tipo,"long double ")) { if(!Campo) {mal=TRUE; mul=10; }}
                   else { Campo=10; mal=FALSE; }
                   if(strcmp(tipo,"unsigned char [",strlen("unsigned char ["))) { if(!Campo) {mal=TRUE; mul=1; }}
                   else { Campo=11; mal=FALSE; }
                   if(strcmp(tipo,"char [",strlen("char ["))) { if(!Campo) {mal=TRUE; mul=1; }}
                   else { Campo=12; mal=FALSE; }
                   if(strcmp(tipo,"unsigned int [",strlen("unsigned int ["))) { if(!Campo) {mal=TRUE;  mul=2;}}
                   else { Campo=13; mal=FALSE; }
                   if(strcmp(tipo,"int [",strlen("int ["))) { if(!Campo) {mal=TRUE; mul=2; }}
                   else { Campo=14; mal=FALSE; }
                   if(strcmp(tipo,"short int [",strlen("short int ["))) { if(!Campo) {mal=TRUE; mul=2; }}
                   else { Campo=15; mal=FALSE; }
                   if(strcmp(tipo,"unsigned long [",strlen("unsigned long ["))) { if(!Campo) {mal=TRUE; mul=4; }}
                   else { Campo=16; mal=FALSE; }
                   if(strcmp(tipo,"long [",strlen("long ["))) { if(!Campo) {mal=TRUE; mul=4; }}
                   else { Campo=17; mal=FALSE; }
                   if(strcmp(tipo,"float [",strlen("float ["))) { if(!Campo) {mal=TRUE; mul=4; }}
                   else { Campo=18; mal=FALSE; }
                   if(strcmp(tipo,"double [",strlen("double ["))) { if(!Campo) {mal=TRUE; mul=8; }}
                   else { Campo=19; mal=FALSE; }
                   if(strcmp(tipo,"long double [",strlen("long double ["))) { if(!Campo) {mal=TRUE; mul=10; }}
                   else { Campo=20; mal=FALSE; }
                   if(Campo>10&&Campo<=20&&arreglo!=2)  { if(!Campo) mal=TRUE; }
                   if(arreglo==10||arreglo==1) mal=TRUE;
                   if(Campo!=11&&Campo!=12&&size==0) mal=TRUE;
                   if(size*mul>MAXMEM-Mem-1) mal=TRUE;
                   if(mal==TRUE) {
                     MouseHide();
                     gotoxy(ix,iy);
                     x=ix;
                     largo=0;
                     largo2=0;
                     arreglo=0;
                     AClose=0;
                     AOpen=0;
                     lnum=0;
                     size=1;
                     print(2,3,"                                     ",WHITE,BLUE,WndActiva->Contenido);
                     WndActiva->PaintWindow();
                     MouseShow();
                     beep();
                   }
                   else W=FALSE;
                 }
               }
             }
           }
           W=TRUE;
          if(QUIT==FALSE) {
           MouseHide();
           print(3,3,cnombre,LIGHTGRAY,BLUE,WndActiva->Contenido);
           print(2,5,"Escriba el nombre del campo:",BLACK,LIGHTGRAY,WndActiva->Contenido);
           print(2,6,"                                     ",WHITE,BLUE,WndActiva->Contenido);
           WndActiva->PaintWindow();
           MouseShow();
           x=WndActiva->iX+3;
           y=WndActiva->iY+6;
           ix=x;
           iy=y;
           gotoxy(x,y);
           largo=0;
           lnum=0;
          }
          if(QUIT==FALSE)
           while(W) {
             MouseActualiza();
             if(LB==TRUE&&!LBON) {
               LBON=TRUE;
               if(!WndActiva->IsHere(MouseX,MouseY)) {
                 QUIT=TRUE;
                 W=FALSE;
               }
             }
             else {
               LBON=FALSE;
               if(kbhit()) {
                 m=getch();
                 if(m>=65&&m<=90) m+=32;
                 if(m>=97&&m<=122) {
                   if(largo<30) {
                     MouseHide();
                     print(x++,y,m);
                     tipo[largo]=m;
                     gotoxy(x,y);
                     MouseShow();
                     largo++;
                   }
                   else beep();
                 }
                 if(m==8) {
                   if(largo) {
                     largo--;
                     tipo[largo]=0;
                     MouseHide();
                     gotoxy(x--,y);
                     print(x,y,' ');
                     gotoxy(x,y);
                     MouseShow();
                   }
                   else beep();
                 }
                 if(m==27) {
                   QUIT=TRUE;
                   W=FALSE;
                 }
                 if(m==13) {
                   tipo[largo++]=' ';
                   tipo[largo]=0;
                   mal=FALSE;
                   NAux=NBase->Next;
                   if(NAux) {
                     while(NAux->Next) {
                       if(!strcmp(tipo,NAux->_name)) mal=TRUE;
                       NAux=NAux->Next;
                     }
                     if(!strcmp(tipo,NAux->_name)) mal=TRUE;
                   }
                   if(!strcmp(tipo,"unsigned char ")) mal=TRUE;
                   if(!strcmp(tipo,"char ")) mal=TRUE;
                   if(!strcmp(tipo,"unsigned int ")) mal=TRUE;
                   if(!strcmp(tipo,"int ")) mal=TRUE;
                   if(!strcmp(tipo,"short int ")) mal=TRUE;
                   if(!strcmp(tipo,"unsigned long ")) mal=TRUE;
                   if(!strcmp(tipo,"long ")) mal=TRUE;
                   if(!strcmp(tipo,"float ")) mal=TRUE;
                   if(!strcmp(tipo,"double ")) mal=TRUE;
                   if(!strcmp(tipo,"long double ")) mal=TRUE;
                   if(mal==TRUE) {
                     MouseHide();
                     gotoxy(ix,iy);
                     x=ix;
                     largo=0;
                     lnum=0;
                     print(2,6,"                                     ",WHITE,BLUE,WndActiva->Contenido);
                     WndActiva->PaintWindow();
                     MouseShow();
                     beep();
                   }
                   else W=FALSE;
                 }
               }
             }
           }
           W=TRUE;
           MouseHide();
//          if(Campo>=13) W=FALSE;
          if(QUIT==FALSE) {
             strcpy(cnombre,tipo);
             print(3,6,tipo,LIGHTGRAY,BLUE,WndActiva->Contenido);
             print(2,8,"Escriba el valor del campo:",BLACK,LIGHTGRAY,WndActiva->Contenido);
             print(2,9,"                                     ",WHITE,BLUE,WndActiva->Contenido);
           WndActiva->PaintWindow();
           MouseShow();

           Valor1=NULL;  Valor2=NULL;  Valor3=NULL;  Valor4=NULL;  Valor5=NULL;
           Valor6=NULL;  Valor7=NULL;  Valor8=NULL;  Valor9=NULL;  Valor10=NULL;

           x=WndActiva->iX+3;
           y=WndActiva->iY+9;
           ix=x;
           iy=y;
           gotoxy(x,y);
           largo=0;
           lnum=0;
          }
          int coma=FALSE;
          if(QUIT==FALSE)
           while(W) {
             MouseActualiza();
             if(LB==TRUE&&!LBON) {
               LBON=TRUE;
               if(!WndActiva->IsHere(MouseX,MouseY)) {
                 QUIT=TRUE;
                 W=FALSE;
               }
             }
             else {
               LBON=FALSE;
               if(kbhit()) {
                 m=getch();
                 int lng=30;
                 if(m>=32&&Campo>=11&&Campo<=12) {
                   if(size) lng=size;
                   if(largo<lng) {
                     MouseHide();
                     print(x++,y,m);
                     tipo[largo]=m;
                     gotoxy(x,y);
                     MouseShow();
                     largo++;
                   }
                   else beep();
                 }
                 if(((m>=65&&m<=90)||(m>=48&&m<=57)||(m>=97&&m<=122))&&Campo>=1&&Campo<=2) {
                   if(largo==0) {
                     MouseHide();
                     print(x++,y,m);
                     tipo[largo]=m;
                     gotoxy(x,y);
                     MouseShow();
                     largo++;
                   }
                   else beep();
                 }
                 if(((m>=48&&m<=57)||m=='.')&&Campo>=8&&Campo<=10) {
                   if(largo<30) {
                     MouseHide();
                     print(x++,y,m);
                     tipo[largo]=m;
                     gotoxy(x,y);
                     MouseShow();
                     largo++;
                   }
                   else beep();
                 }
                 if(m>=48&&m<=57&&Campo>=3&&Campo<=7) {
                   if(largo<30) {
                     MouseHide();
                     print(x++,y,m);
                     tipo[largo]=m;
                     gotoxy(x,y);
                     MouseShow();
                     largo++;
                   }
                   else beep();
                 }
                 if(((m>=48&&m<=57)||m=='.'||m==',')&&Campo>=18&&Campo<=20) {
                   if(largo<30) {
                     if(m==',') {
                       if(coma==FALSE) {
                         coma=TRUE;
                         MouseHide();
                         print(x++,y,m);
                         tipo[largo]=m;
                         gotoxy(x,y);
                         MouseShow();
                         largo++;
                       }
                     }
                     else {
                       coma=FALSE;
                       MouseHide();
                       print(x++,y,m);
                       tipo[largo]=m;
                       gotoxy(x,y);
                       MouseShow();
                       largo++;
                     }
                   }
                   else beep();
                 }
                 if(((m>=48&&m<=57)||m==',')&&Campo>=13&&Campo<=17) {
                   if(largo<30) {
                     if(m==',') {
                       if(coma==FALSE) {
                         coma=TRUE;
                         MouseHide();
                         print(x++,y,m);
                         tipo[largo]=m;
                         gotoxy(x,y);
                         MouseShow();
                         largo++;
                       }
                     }
                     else {
                       coma=FALSE;
                       MouseHide();
                       print(x++,y,m);
                       tipo[largo]=m;
                       gotoxy(x,y);
                       MouseShow();
                       largo++;
                     }
                   }
                   else beep();
                 }
                 if(m==8) {
                   if(largo) {
                     largo--;
                     tipo[largo]=0;
                     MouseHide();
                     gotoxy(x--,y);
                     print(x,y,' ');
                     gotoxy(x,y);
                     MouseShow();
                   }
                   else beep();
                 }
                 if(m==27) {
                   QUIT=TRUE;
                   W=FALSE;
                 }
                 if(m==13) {
                   tipo[largo]=0;
                   if(tipo[largo-1]==',') tipo[largo-1]=0;
                   if((Campo==11||Campo==12)&&size==0)
                     size=strlen(tipo)+1;
                   mal=FALSE;
                   if(largo==0) mal=TRUE;
                   if(mal==TRUE) {
                     MouseHide();
                     gotoxy(ix,iy);
                     x=ix;
                     largo=0;
                     lnum=0;
                     print(2,9,"                                     ",WHITE,BLUE,WndActiva->Contenido);
                     WndActiva->PaintWindow();
                     MouseShow();
                     beep();
                     beep();
                     beep();
                     beep();
                   }
                    else {
                     int pos;
                     if(Campo==1 ||Campo==11) Valor1  = new unsigned char [size];
                     if(Campo==2 ||Campo==12) Valor2  = new char [size];
                     if(Campo==3 ||Campo==13) Valor3  = new unsigned int [size];
                     if(Campo==4 ||Campo==14) Valor4  = new int [size];
                     if(Campo==5 ||Campo==15) Valor5  = new short int [size];
                     if(Campo==6 ||Campo==16) Valor6  = new unsigned long [size];
                     if(Campo==7 ||Campo==17) Valor7  = new long [size];
                     if(Campo==8 ||Campo==18) Valor8  = new float [size];
                     if(Campo==9 ||Campo==19) Valor9  = new double [size];
                     if(Campo==10||Campo==20) Valor10 = new long double [size];

                     if(Campo!=1&&Campo!=2&&Campo!=11&&Campo!=12) {
                       char *cad;
                       cad=tipo;
                       largo=0;
                       pos=0;
                       char num[10];
                       gotoxy(1,5);
                       while(*cad) {
                         if(*cad==','||*(cad+1)==0) {
                           if(*cad!=',') num[largo++]=*cad;
                           num[largo]=0;
                           if(Campo==3 ||Campo==13) Valor3[pos]=atoi(num);
                           if(Campo==4 ||Campo==14) {
                             Valor4[pos]=atoi(num);
                           }
                           if(Campo==5 ||Campo==15) Valor5[pos]=atoi(num);
                           if(Campo==6 ||Campo==16) Valor6[pos]=atol(num);
                           if(Campo==7 ||Campo==17) Valor7[pos]=atol(num);
                           if(Campo==8 ||Campo==18) Valor8[pos]=atof(num);
                           if(Campo==9 ||Campo==19) Valor9[pos]=atof(tipo);
                           if(Campo==10||Campo==20) Valor10[pos]=_atold(tipo);
                           pos++;
                           largo=0;
                         }
                         else {
                           num[largo++]=*cad;
                         }
                         cad++;
                       }
                     }
                     else {
                       pos=0;
                       if(Campo==1) Valor1[0]=tipo[0];
                       if(Campo==2) Valor2[0]=tipo[0];
                       if(Campo==11) {
                         while(tipo[pos]) {
                           Valor1[pos]=tipo[pos];
                           pos++;
                         }
                         Valor1[pos]=0;
                       }
                       if(Campo==12) {
                         while(tipo[pos]) {
                           Valor2[pos]=tipo[pos];
                           pos++;
                         }
                         Valor2[pos]=0;
                       }
                     }
                     W=FALSE;
                   }
                 }
               }
             }
           }
          if(QUIT==FALSE) {
           int oldsize=size;
           if(Campo>=3&&Campo<=5) size=2;
           if(Campo>=6&&Campo<=8) size=4;
           if(Campo==9) size=8;
           if(Campo==10) size=10;
           if(Campo>=13&&Campo<=15) size*=2;
           if(Campo>=16&&Campo<=18) size*=4;
           if(Campo==19) size*=8;
           if(Campo==20) size*=10;

           if(Mem+size<MAXMEM&&Campos+1<MAXCAMPOS) {
             Mem+=size;
             Campos++;
             Nodo *NAux;
             NAux=new Nodo(Campo, cnombre, oldsize, size);
             NTope->Next=NAux;
             NAux->Prev=NTope;
             NTope=NAux;
             NTope->Valor1=Valor1;
             NTope->Valor2=Valor2;
             NTope->Valor3=Valor3;
             NTope->Valor4=Valor4;
             NTope->Valor5=Valor5;
             NTope->Valor6=Valor6;
             NTope->Valor7=Valor7;
             NTope->Valor8=Valor8;
             NTope->Valor9=Valor9;
             NTope->Valor10=Valor10;
           }
           else {
             beep();
           }
          }
           Destroy();
           gotoxy(1,1);
           if(QUIT==FALSE) {
             MenuAccion(11);
             MenuAccion(12);
             MenuAccion(30);
             WndActiva->PaintWindow();
             MouseShow();

           }
           break;
   case 14:
           MenuAccion(11);
           MenuAccion(12);
           MenuAccion(30);
           WndActiva->PaintWindow();
           MouseShow();
           break;
   case 30: NAux=NBase->Next;
            Create("Estructura",WS_STANDAR,1,1,1,34,14);
            if(WndActiva->iAlto>2) {
              for(iYY=1;iYY<WndActiva->iAlto-1-WndActiva->PlusShadowY;iYY++)
                for(int iXX=1+WndActiva->PlusX;iXX<WndActiva->iAncho-1-WndActiva->PlusShadowX-WndActiva->PlusX;iXX++)
                  print(iXX,iYY,' ',WHITE,BLUE,WndActiva->Contenido);
              char t[20];
              char n[5];
              char a[20];
              int q;
              x=2;
              y=2;
              print(x,y,"struct ",WHITE,BLUE,WndActiva->Contenido);
              print(x+7,y,"NOMBRE ",YELLOW,BLUE,WndActiva->Contenido);
              print(x+14,y++,'{',WHITE,BLUE,WndActiva->Contenido);
              x+=2;
              if(NAux) {
                while(NAux->Next) {
                  QueEs(t,n,a,NAux);
                  print(x,y,t,WHITE,BLUE,WndActiva->Contenido);
                  q=strlen(t)+1;
                  print(x+q,y,NAux->_name,YELLOW,BLUE,WndActiva->Contenido);
                  q+=(strlen(NAux->_name)-1);
                  if(NAux->_tipo>=11) {
                    print(x+(q++),y,'[',WHITE,BLUE,WndActiva->Contenido);
                    itoa(NAux->_size,n,10);
                    print(x+q,y,n,LIGHTCYAN,BLUE,WndActiva->Contenido);
                    q+=strlen(n);
                    print(x+(q++),y,']',WHITE,BLUE,WndActiva->Contenido);
                  }
                  print(x+q,y,';',WHITE,BLUE,WndActiva->Contenido);
                  y++;
                  NAux=NAux->Next;
                }
                QueEs(t,n,a,NAux);
                print(x,y,t,WHITE,BLUE,WndActiva->Contenido);
                q=strlen(t)+1;
                print(x+q,y,NAux->_name,YELLOW,BLUE,WndActiva->Contenido);
                q+=(strlen(NAux->_name)-1);
                if(NAux->_tipo>=11) {
                  print(x+(q++),y,'[',WHITE,BLUE,WndActiva->Contenido);
                  itoa(NAux->_size,n,10);
                  print(x+q,y,n,LIGHTCYAN,BLUE,WndActiva->Contenido);
                  q+=strlen(n);
                  print(x+(q++),y,']',WHITE,BLUE,WndActiva->Contenido);
                }
                print(x+q,y,';',WHITE,BLUE,WndActiva->Contenido);
                y++;
              }
              else print(x+1,y,"// Estructura vacia",LIGHTGRAY,BLUE,WndActiva->Contenido);
              x-=2;
              print(x,y,"};",WHITE,BLUE,WndActiva->Contenido);
            }
            break;
   case 12: Create("Pila",WS_STANDAR,4,65,2,16,23);
            char nam[4];
            x=1;
            y=1;
            if(WndActiva->iAlto>2) {
              for(iYY=1;iYY<WndActiva->iAlto-1-WndActiva->PlusShadowY;iYY++)
                for(int iXX=1+WndActiva->PlusX;iXX<WndActiva->iAncho-1-WndActiva->PlusShadowX-WndActiva->PlusX;iXX++)
                  print(iXX,iYY,' ',WHITE,BLUE,WndActiva->Contenido);
              for(int t=1;t<=tope;t++) {
                itoa(pila[t],nam,10);
                print(x,y,nam,WHITE,BLUE,WndActiva->Contenido);
                x+=strlen(nam)+1;
                if(x>WndActiva->iAncho-3) {
                  x=1;
                  y++;
                }
              }
            }
            break;
   case 11: NAux=NBase->Next;
            Create("Memoria",WS_STANDAR,3,35,2,30,23);
            if(WndActiva->iAlto>2) {
              for(iYY=1;iYY<WndActiva->iAlto-1-WndActiva->PlusShadowY;iYY++)
                for(int iXX=1+WndActiva->PlusX;iXX<WndActiva->iAncho-1-WndActiva->PlusShadowX-WndActiva->PlusX;iXX++)
                  print(iXX,iYY,' ',WHITE,BLUE,WndActiva->Contenido);
              for(int M=1;M<=tope;M++)
                Blocks(pila[M],0,0,WndActiva->Contenido);
              if(NAux) {
                unsigned char *Lugar;
                unsigned char Byte;
                int Color=2;
                while(NAux&&NAux->Prev) {
                  if(NAux->_tipo==1 ||NAux->_tipo==11) Lugar = (unsigned char *) NAux->Valor1;
                  if(NAux->_tipo==2 ||NAux->_tipo==12) Lugar = (unsigned char *) NAux->Valor2;
                  if(NAux->_tipo==3 ||NAux->_tipo==13) Lugar = (unsigned char *) NAux->Valor3;
                  if(NAux->_tipo==4 ||NAux->_tipo==14) Lugar = (unsigned char *) NAux->Valor4;
                  if(NAux->_tipo==5 ||NAux->_tipo==15) Lugar = (unsigned char *) NAux->Valor5;
                  if(NAux->_tipo==6 ||NAux->_tipo==16) Lugar = (unsigned char *) NAux->Valor6;
                  if(NAux->_tipo==7 ||NAux->_tipo==17) Lugar = (unsigned char *) NAux->Valor7;
                  if(NAux->_tipo==8 ||NAux->_tipo==18) Lugar = (unsigned char *) NAux->Valor8;
                  if(NAux->_tipo==9 ||NAux->_tipo==19) Lugar = (unsigned char *) NAux->Valor9;
                  if(NAux->_tipo==10||NAux->_tipo==20) Lugar = (unsigned char *) NAux->Valor10;
                  for(M=0;M<NAux->_bytes;M++) {
                    Byte=*Lugar;
                    Blocks(NAux->BLK[M],Color,Byte,WndActiva->Contenido);
                    Lugar++;
                  }
                  Color++;
                  if(Color==1) Color++;
                  if(Color>15) Color=2;
                  NAux=NAux->Next;
                }
              }
            }
            break;
   case 15:
           NAux=NBase->Next;
           if(Campos&&NAux) {
             MouseHide();
             Create("Consultar dato (ESC aborta)",WS_NOCLOSEBOX+WS_DLGFRAME+WS_GRAY+WS_CAPTION,50,20,6,40,12);
             print(2,2,"Escriba el dato a consultar: ",BLACK,LIGHTGRAY,WndActiva->Contenido);
             print(30,2,"    ",WHITE,BLUE,WndActiva->Contenido);
             WndActiva->PaintWindow();
             MouseShow();
             int x=WndActiva->iX+2;
             int y=WndActiva->iY+3;
             char num[4];
             int IDN=1;
             BOOL QUIT=TRUE;
             // Mostrar opciones a borrar:
             while(NAux->Next) {
               itoa(IDN++,num,10);
               print(x,y,num,RED,LIGHTGRAY);
               print(x+3,y,NAux->_name,BLUE,LIGHTGRAY);
               y++;
               if(y>WndActiva->iY+10) {
                 y=WndActiva->iY+3;
                 x+=15;
               }
               NAux=NAux->Next;
             }
             itoa(IDN++,num,10);
             print(x,y,num,RED,LIGHTGRAY);
             print(x+3,y,NAux->_name,BLUE,LIGHTGRAY);
             // end mostrar...
             MouseShow();
             x=WndActiva->iX+31;
             y=WndActiva->iY+2;
             int ix=x;
             int iy=y;
             gotoxy(x,y);
             BOOL W=TRUE;
             BOOL LBON=FALSE;
             int largo=0;
             int todel;
             char m;
             char tipo[3];
             while(W) {
               MouseActualiza();
               if(LB==TRUE&&!LBON) {
                 LBON=TRUE;
                 if(!WndActiva->IsHere(MouseX,MouseY)) W=FALSE;
               }
               else {
                 LBON=FALSE;
                 if(kbhit()) {
                   m=getch();
                   if(m>=48&&m<=57) {
                     if(largo<2) {
                       MouseHide();
                       print(x++,y,m);
                       tipo[largo]=m;
                       gotoxy(x,y);
                       MouseShow();
                       largo++;
                     }
                     else beep();
                   }
                   if(m==8) {
                     if(largo) {
                       largo--;
                       tipo[largo]=0;
                       MouseHide();
                       gotoxy(x--,y);
                       print(x,y,' ');
                       gotoxy(x,y);
                       MouseShow();
                     }
                     else beep();
                   }
                   if(m==27) W=FALSE;
                   if(m==13) {
                     mal=TRUE;
                     tipo[largo]=0;
                     todel=atoi(tipo);
                   // Consultar:
                     if(todel<=Campos&&todel>0) {
                       IDN=1;
                       NAux=NBase->Next;
                       while(NAux->Next) {
                         if(IDN==todel) break;
                         IDN++;
                         NAux=NAux->Next;
                       }
                       if(IDN==todel) {
                         gotoxy(1,1);
                         for(iYY=1;iYY<WndActiva->iAlto-1-WndActiva->PlusShadowY;iYY++)
                           for(int iXX=1+WndActiva->PlusX;iXX<WndActiva->iAncho-1-WndActiva->PlusShadowX-WndActiva->PlusX;iXX++)
                             print(iXX,iYY,' ',BLACK,LIGHTGRAY,WndActiva->Contenido);
                         WndActiva->SetWindowText("Consulta:");
                         char nume[20];
                         char arreglo[20];
                         QueEs(tipo,nume,arreglo,NAux);

                         print(2+2,  2, "Nombre:",RED,LIGHTGRAY,WndActiva->Contenido);
                         print(2+10, 2, NAux->_name,BLUE,LIGHTGRAY,WndActiva->Contenido);
                         print(2+2,  4, "Tipo:",RED,LIGHTGRAY,WndActiva->Contenido);
                         print(2+2+6,  4, tipo,BLUE,LIGHTGRAY,WndActiva->Contenido);
                         print(2+4+strlen(tipo)+6, 4, arreglo,BLUE,LIGHTGRAY,WndActiva->Contenido);
                         print(2+2,  6, "Valor:",RED,LIGHTGRAY,WndActiva->Contenido);
                         print(2+10, 6, nume,BLUE,LIGHTGRAY,WndActiva->Contenido);
                         itoa(NAux->_bytes,nume,10);
                         print(2+2,  7, "Tama¤o en memoria:",RED,LIGHTGRAY,WndActiva->Contenido);
                         print(2+23, 7, nume,BLUE,LIGHTGRAY,WndActiva->Contenido);
                         x=4;
                         y=9;
                         print(2+2,  8, "Bloques que ocupa:",RED,LIGHTGRAY,WndActiva->Contenido);
                         for(int t=0;t<NAux->_bytes;t++) {
                           itoa(NAux->BLK[t],nume,10);
                           print(x,y,nume,BLUE,LIGHTGRAY,WndActiva->Contenido);
                           x+=strlen(nume)+1;
                         }
                         WndActiva->PaintWindow();

                         W=FALSE;
                         mal=FALSE;
                         QUIT=FALSE;
                         getch();
                       }
                     }
                   // end consulta
                     if(mal==TRUE) {
                       largo=0;
                       x=ix;
                       print(34,2,"    ",WHITE,BLUE,WndActiva->Contenido);
                       WndActiva->PaintWindow();
                       MouseShow();
                       beep();
                     }
                   }
                 }
               }
             }
           Destroy();
           gotoxy(1,1);
           if(QUIT==FALSE) {
             MenuAccion(11);
             MenuAccion(12);
             MenuAccion(30);
             MouseHide();
             WndActiva->PaintWindow();
             MouseShow();
           }
           }
           break;
   case 7:
           NAux=NBase->Next;
           if(Campos&&NAux) {
             MouseHide();
             Create("Borrar dato (ESC aborta)",WS_NOCLOSEBOX+WS_DLGFRAME+WS_GRAY+WS_CAPTION,50,20,6,40,12);
             print(2,2,"Escriba numero de dato a borrar: ",BLACK,LIGHTGRAY,WndActiva->Contenido);
             print(34,2,"    ",WHITE,BLUE,WndActiva->Contenido);
             WndActiva->PaintWindow();
             MouseShow();
             int x=WndActiva->iX+2;
             int y=WndActiva->iY+3;
             char num[4];
             int IDN=1;
             BOOL QUIT=TRUE;
             // Mostrar opciones a borrar:
             while(NAux->Next) {
               itoa(IDN++,num,10);
               print(x,y,num,RED,LIGHTGRAY);
               print(x+3,y,NAux->_name,BLUE,LIGHTGRAY);
               y++;
               if(y>WndActiva->iY+10) {
                 y=WndActiva->iY+3;
                 x+=15;
               }
               NAux=NAux->Next;
             }
             itoa(IDN++,num,10);
             print(x,y,num,RED,LIGHTGRAY);
             print(x+3,y,NAux->_name,BLUE,LIGHTGRAY);
             // end mostrar...
             MouseShow();
             x=WndActiva->iX+35;
             y=WndActiva->iY+2;
             int ix=x;
             int iy=y;
             gotoxy(x,y);
             BOOL W=TRUE;
             BOOL LBON=FALSE;
             int largo=0;
             int todel;
             char m;
             char tipo[3];
             while(W) {
               MouseActualiza();
               if(LB==TRUE&&!LBON) {
                 LBON=TRUE;
                 if(!WndActiva->IsHere(MouseX,MouseY)) W=FALSE;
               }
               else {
                 LBON=FALSE;
                 if(kbhit()) {
                   m=getch();
                   if(m>=48&&m<=57) {
                     if(largo<2) {
                       MouseHide();
                       print(x++,y,m);
                       tipo[largo]=m;
                       gotoxy(x,y);
                       MouseShow();
                       largo++;
                     }
                     else beep();
                   }
                   if(m==8) {
                     if(largo) {
                       largo--;
                       tipo[largo]=0;
                       MouseHide();
                       gotoxy(x--,y);
                       print(x,y,' ');
                       gotoxy(x,y);
                       MouseShow();
                     }
                     else beep();
                   }
                   if(m==27) W=FALSE;
                   if(m==13) {
                     mal=TRUE;
                     tipo[largo]=0;
                     todel=atoi(tipo);
                   // Borrar:
                     if(todel<=Campos&&todel>0) {
                       IDN=1;
                       NAux=NBase->Next;
                       while(NAux->Next) {
                         if(IDN==todel) break;
                         IDN++;
                         NAux=NAux->Next;
                       }
                       if(IDN==todel) {
                         Nodo *Next;
                         Nodo *Prev;
                         Next=NAux->Next;
                         Prev=NAux->Prev;
                         Prev->Next=Next;
                         Mem-=NAux->_bytes;
                         Campos--;
                         if(Next) Next->Prev=Prev;
                         else NTope=Prev;
                         delete NAux;
                         W=FALSE;
                         mal=FALSE;
                         QUIT=FALSE;
                       }
                     }
                   // end borrar
                     if(mal==TRUE) {
                       largo=0;
                       x=ix;
                       print(34,2,"    ",WHITE,BLUE,WndActiva->Contenido);
                       WndActiva->PaintWindow();
                       MouseShow();
                       beep();
                     }
                   }
                 }
               }
             }
           Destroy();
           gotoxy(1,1);
           if(QUIT==FALSE) {
             MenuAccion(11);
             MenuAccion(12);
             MenuAccion(30);
             MouseHide();
             WndActiva->PaintWindow();
             MouseShow();
           }
           }
           break;
  default: beep();
  }
  MouseShow();
}
return TRUE;
}
void CDesk::QueEs(char *tipo, char *nume, char *arreglo, Nodo *NAux){
  if(NAux->_tipo>10) strcpy(arreglo, "(ARREGLO)");
  else arreglo[0]=0;
  if(NAux->_tipo==1||NAux->_tipo==11) {
    strcpy(tipo,"unsigned char");
    nume[0]=NAux->Valor1[0];
    nume[1]=0;
  }
  if(NAux->_tipo==2||NAux->_tipo==12) {
    strcpy(tipo,"char");
    nume[0]=NAux->Valor2[0];
    nume[1]=0;
  }
  if(NAux->_tipo==3||NAux->_tipo==13) {
    strcpy(tipo,"unsigned int");
    itoa(*NAux->Valor3,nume,10);
  }
  if(NAux->_tipo==4||NAux->_tipo==14) {
    strcpy(tipo,"int");
    itoa(*NAux->Valor4,nume,10);
  }
  if(NAux->_tipo==5||NAux->_tipo==15) {
    strcpy(tipo,"short int");
    itoa(*NAux->Valor5,nume,10);
  }
  if(NAux->_tipo==6||NAux->_tipo==16) {
    strcpy(tipo,"unsigned long");
    ultoa(*NAux->Valor5,nume,10);
  }
  if(NAux->_tipo==7||NAux->_tipo==17) {
    strcpy(tipo,"long");
    ltoa(*NAux->Valor5,nume,10);
  }
  if(NAux->_tipo==8||NAux->_tipo==18) {
    strcpy(tipo,"float");
    strcpy(nume,"numero flotante");
  }
  if(NAux->_tipo==9||NAux->_tipo==19) {
    strcpy(tipo,"double");
    strcpy(nume,"numero doble");
  }
  if(NAux->_tipo==10||NAux->_tipo==20) {
    strcpy(tipo,"long double");
    strcpy(nume,"numero largo doble");
  }
}
void CDesk::Blocks (int Lugar, int Color, char Byte, unsigned char far *screen ) {
  int Alto=WndActiva->iAlto-2;
//  int x=((((MAXMEM-1)/Alto)-1)*15)+2;
  int x=WndActiva->iAncho-15;
  int y=Alto+1;
  while(Lugar>Alto) {
    x-=15;
    Lugar-=Alto;
  }
  char bin[]="00000000";
  int q=1, b;
  for(int d=0;d<8;d++) {
    b=Byte&q;
    q = q<<1;
    if(b!=0) bin[7-d]='1';
  }
  char num[4];
  itoa(Byte, num, 16);
  print(x,y-Lugar,bin,Color,BLUE,screen);
  print(x+8,y-Lugar,'-',Color,BLUE,screen);
  print(x+9,y-Lugar,num,Color,BLUE,screen);
  print(x+12,y-Lugar,Byte,Color,BLUE,screen);
}


