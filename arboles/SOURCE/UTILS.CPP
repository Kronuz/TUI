#include "utils.h"
int Instalado=FALSE;
int Activo=FALSE;
int LB,RB,MouseX,MouseY;

void beep(void)
{
  sound(1000);
  delay(100);
  nosound();
}
void print(int x, int y, char c, int fc, int bc,
           unsigned char far *screen)
{
  if(x>=1&&x<=80&&y>=1&&y<=25) {
   x--;
   y--;
   int color;
   screen[((((y<<4)+(y<<6))+x)<<1)]=c;
   if(bc!=NOCOLOR&&fc!=NOCOLOR) {
     color=(bc<<4)+fc;
     screen[((((y<<4)+(y<<6))+x)<<1)+1]=color;
   }
 }
}
void print(int x, int y, char *str, int fc, int bc,
           unsigned char far *screen)
{
  char *str_aux;
  str_aux=str;
  while(*str_aux)
    print(x++, y, *str_aux++, fc, bc,screen);
}
int strlen(char *str)
{
  int q=0;
  char *str_aux;
  str_aux=str;
  while(*str_aux) {
    if(*str_aux!='&') q++;
    str_aux++;
  }
  return q;
}
void strcpy(char *dest, char *src, int max)
{
  int q=0;
  char *dest_aux;
  char *src_aux;
  src_aux=src;
  dest_aux=dest;
  while(*src_aux) {
    if(max) {
      q++;
      if(q>=max-1) break;
    }
    *dest_aux=*src_aux;
    dest_aux++;
    src_aux++;
  }
  *dest_aux=0;
}
unsigned char Get_Scan_Code( void )
{
  unsigned char r;
  asm {
    mov ah, 1
    int 0x16
    jz empty
    mov ah, 0
    int 0x16
    mov al, ah
    mov ah, 0
    jmp done
  }
  empty:
    asm mov ax, 0;
  done:
    asm mov r, al;
  return r;
}
unsigned char To_Scan_Code( unsigned char Ascii, int A )
{
  if(Ascii>=97&&Ascii<=122) Ascii-=32;
  if((Ascii>=65&&Ascii<=90)||
     (Ascii>=48&&Ascii<=57)) {
       // Numeros:
     if(!A) {
     switch(Ascii) {
       case 48:  return 11;
       case 49:  return 2;
       case 50:  return 3;
       case 51:  return 4;
       case 52:  return 5;
       case 53:  return 6;
       case 54:  return 7;
       case 55:  return 8;
       case 56:  return 9;
       case 57:  return 10;
     }
     }
     else {
     switch(Ascii) {
       case 48:  return 129;
       case 49:  return 120;
       case 50:  return 121;
       case 51:  return 122;
       case 52:  return 123;
       case 53:  return 124;
       case 54:  return 125;
       case 55:  return 126;
       case 56:  return 127;
       case 57:  return 128;
     }
     }
     switch(Ascii) {
       // Letras:
       case 65:  return 30;
       case 66:  return 48;
       case 67:  return 46;
       case 68:  return 32;
       case 69:  return 18;
       case 70:  return 33;
       case 71:  return 34;
       case 72:  return 35;
       case 73:  return 23;
       case 74:  return 36;
       case 75:  return 37;
       case 76:  return 38;
       case 77:  return 50;
       case 78:  return 49;
       case 79:  return 24;
       case 80:  return 25;
       case 81:  return 16;
       case 82:  return 19;
       case 83:  return 31;
       case 84:  return 20;
       case 85:  return 22;
       case 86:  return 47;
       case 87:  return 17;
       case 88:  return 45;
       case 89:  return 21;
       case 90:  return 44;
     }
  }
  return 0;
}
unsigned char Get_Ascii_Key( void )
{
  if(_bios_keybrd(_KEYBRD_READY))
    return(_bios_keybrd(_KEYBRD_READ));
  return 0;
}
unsigned int Get_Control_Keys( unsigned int mask )
{
  return (mask & _bios_keybrd(_KEYBRD_SHIFTSTATUS));
}
/////////// M O U S E ////////////////
void MousePos(int mx, int my)
{
  if(Instalado==TRUE) {
    my*=192;
    my/=25;
    mx*=79;
    mx/=10;
    asm {
      mov ax, 4
      mov cx, mx
      mov dx, my
      int 0x33
    }
  }
}
void MouseHide(void)
{
  if(Instalado==TRUE&&Activo==TRUE) {
    Activo=FALSE;
    asm {
      mov ax,2
      int 0x33
    }
  }
}
void MouseShow(void)
{
  if(Instalado==TRUE&&Activo==FALSE) {
    Activo=TRUE;
    asm{
      mov ax, 1
      int 0x33
    }
  }
}
void MouseInit(void)
{
  unsigned int res;
  asm {
    mov ax, 0
    int 0x33
    mov res, ax
  }
  if(res==0xffff) {
    Instalado=TRUE;
    MousePos(0,0);
  }
  else Instalado=FALSE;
  MouseX=MouseY=0;
  RB=LB=FALSE;
}
void MouseActualiza(void)
{
  if(Instalado==TRUE) {
    int r_BX;
    int r_CX;
    int r_DX;
    asm {
      mov ax, 3
      int 0x33
      mov r_BX, bx
      mov r_CX, cx
      mov r_DX, dx
    }
    if((r_BX&1)) LB=TRUE;
    else LB=FALSE;
    if((r_BX&2)) RB=TRUE;
    else RB=FALSE;
    MouseX=r_CX*10/79;
    MouseY=r_DX*25/192;
    MouseX++;
    MouseY++;
    if(MouseX<1) MouseX=1;
    if(MouseY<1) MouseY=1;
    if(MouseX>80) MouseX=80;
    if(MouseY>25) MouseY=25;
  }
}

