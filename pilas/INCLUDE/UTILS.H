#include <bios.h>
#if !defined( __UTILS_H )
#define __UTILS_H

#define SHIFT_R          0x0001
#define SHIFT_L          0x0002
#define CTRL             0x0004
#define ALT              0x0008
#define SCROLL_LOCK_ON   0x0010
#define NUM_LOCK_ON      0x0020
#define CAPS_LOCK_ON     0x0040
#define INSERT_MODE      0x0080
#define CTRL_L           0x0100
#define ALT_L            0x0200
#define CTRL_R           0x0400
#define ALT_R            0x0800
#define SCROLL_LOCK_DWN  0x1000
#define NUM_LOCK_DWN     0x2000
#define CAPS_LOCK_DWN    0x4000
#define SYS_REQ_DWN      0x8000


#define NA                 0
#define NULL               0
#define FALSE              0
#define TRUE               1

#if !defined(__COLORS)
#define __COLORS

enum COLORS {
    BLACK,          /* dark colors */
    BLUE,
    GREEN,
    CYAN,
    RED,
    MAGENTA,
    BROWN,
    LIGHTGRAY,
    DARKGRAY,       /* light colors */
    LIGHTBLUE,
    LIGHTGREEN,
    LIGHTCYAN,
    LIGHTRED,
    LIGHTMAGENTA,
    YELLOW,
    WHITE,
    NOCOLOR
};
#endif //__COLORS
#include <dos.h>

extern void beep(void);
extern void print(int x, int y, char c, int bc=NOCOLOR, int fc=NOCOLOR,
           unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0));
extern void print(int x, int y, char *str, int bc=NOCOLOR, int fc=NOCOLOR,
           unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0));
extern int strlen(char *str);
extern void strcpy(char *dest, char *src, int max=0);
extern unsigned char To_Scan_Code( unsigned char Ascii, int A=0 );
extern unsigned int Get_Control_Keys( unsigned int mask );
extern unsigned char Get_Ascii_Key( void );
extern unsigned char Get_Scan_Code( void );
extern void MousePos(int mx, int my);
extern void MouseHide(void);
extern void MouseShow(void);
extern void MouseInit(void);
extern void MouseActualiza(void);

//////// VARIABLES GLOBALES
 extern int Instalado;
 extern int Activo;
 extern int LB, RB, MouseX, MouseY;

#endif  // __UTILS_H
