#include <dos.h>
#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define SPEED 30
struct campos {
  char campo1;      // 1 byte
  int campo2;       // 2 bytes
  long campo3;      // 4 bytes
  char campo4[5];   // 5 bytes
  double campo5;    // 8 bytes
} campos;
unsigned int bp, ya=0;
void caja(int x1,int y1,int x2, int y2)
{
  int x,y;
  textbackground(0);
  textcolor(7);
  for(y=y1+1;y<y2;y++)
    for(x=x1+1;x<x2;x++) {
      gotoxy(x,y);cprintf(" ");
    }
  textcolor(10);
  for(y=y1+1;y<y2;y++) {
    gotoxy(x1,y); cprintf("³");
    gotoxy(x2,y); cprintf("³");
  }
  for(x=x1+1;x<x2;x++) {
    gotoxy(x,y1); cprintf("Ä");
    gotoxy(x,y2); cprintf("Ä");
  }
  gotoxy(x1,y1); cprintf("Ú");
  gotoxy(x2,y1); cprintf("¿");
  gotoxy(x1,y2); cprintf("À");
  gotoxy(x2,y2); cprintf("Ù");

}
void prncod(int color)
{
  int c7=7;
  int c11=11;
  int c14=14;
  int c15=15;
  if(color) {
    c7=color;
    c11=color;
    c14=color;
    c15=color;
  }
  textbackground(1); gotoxy(1,1);
  textcolor(c15); cprintf("    struct"); textcolor(c14); cprintf(" campos"); textcolor(c15); cprintf(" {\n\r");
  textcolor(c15); cprintf("      char"); textcolor(c14); cprintf(" campo1"); textcolor(c15); cprintf(";      "); textcolor(c7); cprintf("/* %2d bytes */\n\r",sizeof(campos.campo1));
  textcolor(c15); cprintf("      int"); textcolor(c14); cprintf(" campo2"); textcolor(c15); cprintf(";       "); textcolor(c7); cprintf("/* %2d bytes */\n\r",sizeof(campos.campo2));
  textcolor(c15); cprintf("      long"); textcolor(c14); cprintf(" campo3"); textcolor(c15); cprintf(";      "); textcolor(c7); cprintf("/* %2d bytes */\n\r",sizeof(campos.campo3));
  textcolor(c15); cprintf("      char"); textcolor(c14); cprintf(" campo4"); textcolor(c15); cprintf("["); textcolor(c11); cprintf("5"); textcolor(c15); cprintf("];   "); textcolor(c7); cprintf("/* %2d bytes */\n\r",sizeof(campos.campo4));
  textcolor(c15); cprintf("      double"); textcolor(c14); cprintf(" campo5"); textcolor(c15); cprintf(";    "); textcolor(c7); cprintf("/* %2d bytes */\n\r",sizeof(campos.campo5));
  textcolor(c15); cprintf("    }"); textcolor(c14); cprintf(" campos"); textcolor(c15); cprintf(";           "); textcolor(c7); cprintf("/* %2d bytes (total)*/\n\r",sizeof(campos));
  textcolor(c14); cprintf("    scanf"); textcolor(c15); cprintf("("); textcolor(c11); cprintf("%cc",'%'); textcolor(c15); cprintf(", &"); textcolor(c14); cprintf("campos.campo1"); textcolor(c15); cprintf("); "); textcolor(c7);
  if(ya==0||campos.campo1==10) cprintf("/* ? */ \n\r");
  else cprintf("/* %c */ \n\r",campos.campo1);
  textcolor(c14); cprintf("    scanf"); textcolor(c15); cprintf("("); textcolor(c11); cprintf("%cu",'%'); textcolor(c15); cprintf(", &"); textcolor(c14); cprintf("campos.campo2"); textcolor(c15); cprintf("); "); textcolor(c7);
  if(!ya) cprintf("/* ? */ \n\r");
  else cprintf("/* %u */ \n\r",campos.campo2);
  textcolor(c14); cprintf("    scanf"); textcolor(c15); cprintf("("); textcolor(c11); cprintf("%clu",'%'); textcolor(c15); cprintf(", &"); textcolor(c14); cprintf("campos.campo3"); textcolor(c15); cprintf(");"); textcolor(c7);
  if(!ya) cprintf("/* ? */ \n\r");
  else cprintf("/* %lu */ \n\r",campos.campo3);
  textcolor(c14); cprintf("    scanf"); textcolor(c15); cprintf("("); textcolor(c11); cprintf("%c4s",'%'); textcolor(c15); cprintf(", "); textcolor(c14); cprintf("campos.campo4"); textcolor(c15); cprintf("); "); textcolor(c7);
  if(!ya) cprintf("/* ? */ \n\r");
  else cprintf("/* %s */ \n\r",campos.campo4);
  textcolor(c14); cprintf("    scanf"); textcolor(c15); cprintf("("); textcolor(c11); cprintf("%clf",'%'); textcolor(c15); cprintf(", &"); textcolor(c14); cprintf("campos.campo5"); textcolor(c15); cprintf(");"); textcolor(c7);
  if(!ya) cprintf("/* ? */ \n\r");
  else cprintf("/* %lf */ \n\r",campos.campo5);
}

void imprime()
{
  int c;
  textbackground(1);
  clrscr();
  prncod(7);
  caja(1,13,79,25);
  gotoxy(4,13);printf("[ Memoria ]");
  gotoxy(32,13);printf("[ Asignacion de memoria en campos estaticos ]");
  gotoxy(53,25);printf("[ Direccion base = ???? ]");
  gotoxy(3,14); printf("Direccion        Contenido\n");
  for(c=15;c<25;c++) {
    gotoxy(4,c); printf("   ????  \n");
  }
  gotoxy(43,14); printf("Direccion        Contenido\n");
  for(c=15;c<25;c++) {
    gotoxy(39,c); printf("³       ????  \n");
  }
  caja(49,2,79,11);
  gotoxy(54,2); printf("[ ip:  0 ]");
  gotoxy(66,2); printf("[ bp: ???? ]");
  gotoxy(53,11); printf("[ Bytes alojados:  0 ]");

}
void point(int a, int b, int x, int color, int bkg)
{
  int y;
  if(a<25) {
    textbackground(bkg);
    textcolor(color);
    if(a!=b) {
      for(y=a;y<b;y++) {
        gotoxy(x,y); cprintf("³");
      }
      gotoxy(x,a); cprintf("Ú%c",16);
      gotoxy(x,b); cprintf("À%c",16);
    }
    else {
      gotoxy(x,a); cprintf("%c",16);
    }
  }
}
void salir(void)
{
  textbackground(0);
  textcolor(7);
  clrscr();
  printf("\n  Instituto Tecnol¢gico de Morelia\n");
  printf("  Tema 10: Campos est ticos en memoria.\n");
  printf("  Estructuras de Datos   Septiembre - 1998.\n\n");
  printf("  Equipo No. 14:\n");
  printf("   þ Germ n M‚ndez Bravo\n");
  printf("   þ Alfredo P‚rez Gonz lez\n");
  printf("   þ Julio C‚sar Aguirre Mor n\n");

  exit(0);
}
void nota(int num, int color)
{
  char m;
  textbackground(0);
  if(num==0||num>5) color=15;
  textcolor(color);
  switch(num) {
    case 0 : gotoxy(51,3);  cprintf("     Se busca una zona para ");
             gotoxy(51,4);  cprintf("acomodar la estructura y se ");
             gotoxy(51,5);  cprintf("se le asigna  una direcci¢n ");
             gotoxy(51,6);  cprintf("base  al  manejador  de  la ");
             gotoxy(51,7);  cprintf("estructura;  en este caso a ");
             gotoxy(51,8);  cprintf("'campos'.                   ");
             gotoxy(51,9);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
    case 1 : gotoxy(51,3);  cprintf("   Una vez que se tiene una ");
             gotoxy(51,4);  cprintf("direcci¢n  base  y una zona ");
             gotoxy(51,5);  cprintf("de memoria asignada, se re- ");
             gotoxy(51,6);  cprintf("serva   memoria  para todos ");
             gotoxy(51,7);  cprintf("los campos de la estructura.");
             gotoxy(51,8);  cprintf("Primero esta un 'char'.     ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
    case 2 : gotoxy(51,3);  cprintf("  En seguida del 'char' hay ");
             gotoxy(51,4);  cprintf("un entero, por lo que ahora ");
             gotoxy(51,5);  cprintf("se reservaran dos bytes.    ");
             gotoxy(51,6);  cprintf("                            ");
             gotoxy(51,7);  cprintf("                            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
    case 3 : gotoxy(51,3);  cprintf(" Un long ocupa cuatro bytes ");
             gotoxy(51,4);  cprintf("de memoria, por lo que se   ");
             gotoxy(51,5);  cprintf("reservan cuatro bytes m s.  ");
             gotoxy(51,6);  cprintf("                            ");
             gotoxy(51,7);  cprintf("                            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
    case 4 : gotoxy(51,3);  cprintf(" El siguiente es un arreglo ");
             gotoxy(51,4);  cprintf("de cinco bytes, por lo que  ");
             gotoxy(51,5);  cprintf("se reservan 5 bytes.        ");
             gotoxy(51,6);  cprintf("                            ");
             gotoxy(51,7);  cprintf("                            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
    case 5 : gotoxy(51,3);  cprintf(" Un double utiliza 8 bytes  ");
             gotoxy(51,4);  cprintf("en la memoria,  por lo que  ");
             gotoxy(51,5);  cprintf("en seguida se reservan los  ");
             gotoxy(51,6);  cprintf("ocho bytes necesarios para  ");
             gotoxy(51,7);  cprintf("contener un double.         ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
    case 6 : prncod(7);
             nota(12,0); gotoxy(13,14);
             while(!kbhit()); m=getch();
             if(m==27) salir();
             prncod(0); textbackground(0); textcolor(15);
             gotoxy(51,3);  cprintf("En seguida, la memoria esta ");
             gotoxy(51,4);  cprintf("lista para contener infor-  ");
             gotoxy(51,5);  cprintf("maci¢n,  al  primer  campo, ");
             gotoxy(51,6);  cprintf("un 'char', que caracter se  ");
             gotoxy(51,7);  cprintf("le debe asignar?            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Favor de responder...      ");
             break;
    case 7 : gotoxy(51,3);  cprintf("Al segundo campo, un entero,");
             gotoxy(51,4);  cprintf("que n£mero se le asignar ?  ");
             gotoxy(51,5);  cprintf("                            ");
             gotoxy(51,6);  cprintf("                            ");
             gotoxy(51,7);  cprintf("                            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Favor de responder...      ");
             break;
    case 8 : gotoxy(51,3);  cprintf("Para el tercer campo se le  ");
             gotoxy(51,4);  cprintf("asignar  el n£mero 'long'.  ");
             gotoxy(51,5);  cprintf("Favor de teclear el n£mero  ");
             gotoxy(51,6);  cprintf("elegido:                    ");
             gotoxy(51,7);  cprintf("                            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Favor de responder...      ");
             break;
    case 9:  gotoxy(51,3);  cprintf("   El penultimo campo es un ");
             gotoxy(51,4);  cprintf("arreglo,  y  ser  utilizado ");
             gotoxy(51,5);  cprintf("como    una    cadena   que ");
             gotoxy(51,6);  cprintf("contiene texto,  que  texto ");
             gotoxy(51,7);  cprintf("se desea que contenga?      ",campos.campo4);
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Favor de responder...      ");
             break;
    case 10: gotoxy(51,3);  cprintf("   En el £ltimo campo, un   ");
             gotoxy(51,4);  cprintf("'double'  que  n£mero  se   ");
             gotoxy(51,5);  cprintf("desea asignar?              ");
             gotoxy(51,6);  cprintf("                            ");
             gotoxy(51,7);  cprintf("                            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Favor de responder...      ");
             break;
    case 11: prncod(7); textbackground(0); textcolor(15);
             gotoxy(51,3);  cprintf("                            ");
             gotoxy(51,4);  cprintf("  Aqui la demostraci¢n de   ");
             gotoxy(51,5);  cprintf("campos est ticos en memoria.");
             gotoxy(51,6);  cprintf("                            ");
             gotoxy(51,7);  cprintf("                            ");
             gotoxy(51,8);  cprintf("                            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Cualquier tecla termina... ");
             break;
    case 12: prncod(7); textbackground(0); textcolor(15);
             gotoxy(51,3);  cprintf(" Aqui termina la asignaci¢n ");
             gotoxy(51,4);  cprintf("de campos  est ticos  en la ");
             gotoxy(51,5);  cprintf("memoria, el compilador debe ");
             gotoxy(51,6);  cprintf("encargarse  de que lo ante- ");
             gotoxy(51,7);  cprintf("rior suceda cada vez que el ");
             gotoxy(51,8);  cprintf("programa inicie.            ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
    default: gotoxy(51,3);  cprintf(" Un campo est tico es parte ");
             gotoxy(51,4);  cprintf("de una estructura est tica, ");
             gotoxy(51,5);  cprintf("y como todas las  variables ");
             gotoxy(51,6);  cprintf("est ticas,  la  memoria que ");
             gotoxy(51,7);  cprintf("utilizan  es  reservada  al ");
             gotoxy(51,8);  cprintf("iniciar el programa.        ");
             gotoxy(51,9);  cprintf("Veamos como se reserva...   ");
             textcolor(7);
             gotoxy(51,10); cprintf(" Presione una tecla...      ");
             break;
  }
}
void stuff(int linea)
{
  static int bytes, color=-2;
  int c, oldbytes,d;
  char *ptrcampo;
  char bin[15];
  char num, q, b;
  char cols[]= {11,9,14,12,15};
  linea--;
  oldbytes=bytes;
  textcolor(cols[color]);
  textbackground(1);
  switch(linea) {
    case  1: gotoxy(72,25); printf("%4X", bp);
             gotoxy(72,2); printf("%4X",bp);
            for(c=0;c<20;c++) {
              if(c<10) {
                gotoxy(47,24-c);
                printf("%4X",bp+c);
              }
              else {
                gotoxy(7,34-c);
                printf("%4X",bp+c);
              }
            }
            break;
    case 2: bytes=sizeof(campos.campo1);
            gotoxy(6,2); cprintf("þ");
            break;
    case 3: bytes+=sizeof(campos.campo2);
            gotoxy(6,3); cprintf("þ");
            break;
    case 4: bytes+=sizeof(campos.campo3);
            gotoxy(6,4); cprintf("þ");
            break;
    case 5: bytes+=sizeof(campos.campo4);
            gotoxy(6,5); cprintf("þ");
            break;
    case 6: bytes+=sizeof(campos.campo5);
            gotoxy(6,6); cprintf("þ");
            break;
    case 7: oldbytes=0;
            color=0;
            bytes=sizeof(campos.campo1);
            break;
    case 8: bytes+=sizeof(campos.campo2);
            break;
    case 9: bytes+=sizeof(campos.campo3);
            break;
    case 10: bytes+=sizeof(campos.campo4);
            break;
    case 11: bytes+=sizeof(campos.campo5);
            break;
  }
if(linea<7) {
  gotoxy(71,11); printf("%2d",bytes);
  textbackground(0);
  for(c=oldbytes;c<bytes;c++) {
    if(c<10) gotoxy(54,24-c);
    else gotoxy(14,34-c);
      cprintf("? ? ? ? ? ? ? ? - ?? - ?");
      delay(SPEED);
  }
  if(oldbytes<10) point(25-oldbytes,25-oldbytes,52,0,0);
  else point(35-oldbytes,35-oldbytes,12,0,0);
  if(bytes<10) point(25-bytes,25-bytes,52,15,0);
  else point(35-bytes,35-bytes,12,15,0);
  color++;
}
else {
  ptrcampo=(char *)&campos;
  textcolor(cols[color]);
  textbackground(0);
  for(c=oldbytes;c<bytes;c++) {
    num=(char)*(ptrcampo+c);
    strcpy(bin,"0 0 0 0 0 0 0 0");
    q=1;
    for(d=0;d<8;d++) {
      b=num&q;
      q = q<<1;
      if(b!=0) bin[14-(d*2)]='1';
    }
    if(c<10) gotoxy(54,24-c);
    else gotoxy(14,34-c);
    if(num > 32) cprintf("%s - %2X - %c", bin, num, num);
    else  cprintf("%s - %2X - %c", bin, num, 'ú');
    delay(SPEED);
  }
  if(linea==7) point(15,15,12,0,0);
  if(oldbytes<10) point(25-oldbytes,25-oldbytes,52,0,0);
  else point(35-oldbytes,35-oldbytes,12,0,0);
  if(bytes<10) point(25-bytes,25-bytes,52,15,0);
  else point(35-bytes,35-bytes,12,15,0);
  color++;
}
  nota(linea, cols[color]);
}
void checa(char q)
{
  char m;
  static int linea;
  if(!q) {
    while(!kbhit());
    m=getch();
    if(m==27) salir();
  }
  linea++;
  stuff(linea);
  gotoxy(60,2); printf("%2d",linea);
}
void corre()
{
  int c;
  randomize();
  nota(100,0);
  gotoxy(13,14);
  bp=(unsigned int) &campos;
  checa(0);
  prncod(0);
  point(1,7,2,10+BLINK,1);
  gotoxy(7,7);
  textcolor(14+BLINK); cprintf("campos");
  gotoxy(13,14);
  checa(0);
  gotoxy(7,7);
  textbackground(1); textcolor(14); cprintf("campos");
  point(1,7,2,12,1);
  for(c=0;c<5;c++) {
    point(c+1,c+1,4,1,1);
    point(c+2,c+2,4,10+BLINK,1);
    gotoxy(13,14);
    checa(0);
  }
  point(6,6,4,1,1);
  point(1,7,2,1,1);
  for(c=0;c<5;c++) {
    point(c+7,c+7,4,1,1);
    point(c+8,c+8,4,10+BLINK,1);
    textcolor(12);
    textbackground(0);
    switch(c) {
      case 0:  gotoxy(52,8); cprintf("caracter?: "); scanf("%c", &campos.campo1); gotoxy(34,8);
               textbackground(1);textcolor(7); cprintf(" %c */ \n\r",campos.campo1); break;
      case 1:  gotoxy(52,6); cprintf("entero?: "); scanf("%u", &campos.campo2); gotoxy(34,9);
               textbackground(1);textcolor(7); cprintf(" %u */ \n\r",campos.campo2); break;
      case 2:  gotoxy(52,8); cprintf("'long'?: "); scanf("%lu", &campos.campo3);gotoxy(34,10);
               textbackground(1);textcolor(7); cprintf(" %lu */ \n\r",campos.campo3); break;
      case 3:  gotoxy(52,8); cprintf("cadena?: "); scanf("%4s", campos.campo4); gotoxy(34,11);
               textbackground(1);textcolor(7); cprintf(" %s */ \n\r",campos.campo4); break;
      case 4:  gotoxy(52,7); cprintf("doble?: "); scanf("%lf", &campos.campo5);gotoxy(34,12);
               textbackground(1);textcolor(7); cprintf(" %lf */ \n\r",campos.campo5); ya=1; break;

    }
   gotoxy(13,14);
   checa(1);
  }
  point(12,12,4,1,1);
  gotoxy(13,14);
  while(!kbhit());
  c=getch();
  salir();
}
void main(void)
{
  imprime();
  corre();
}

/* Funcion para forzar al inteligente compilador a ligar la libreria f-p */
static void forcefloat(float *p) {
 float f = *p;
 forcefloat(&f);
}