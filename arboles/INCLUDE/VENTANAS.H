#if !defined( __UTILS_H )
  #include "utils.h"
#endif

#if !defined( __VENTANAS_H )
#define __VENTANAS_H
#define OFF              0
#define ON               1
#define MIN_X            1
#define MIN_Y            2
#define MAX_X            80
#define MAX_Y            24
#define MIN_ANCHO        16
#define MIN_ALTO         2
#define NAME_LONG        30   // Debe ser => MIN_ANCHO-6
#define DESC_LONG        65   // NAME_LONG & DESC_LONG sirven para los menus
#define INIT_X           1
#define INIT_Y           2
#define INIT_ANCHO       50
#define INIT_ALTO        15
#define MAX_ALTO         MAX_Y-MIN_Y+2
#define MAX_ANCHO        MAX_X-MIN_X+1
#define LEFT             1
#define RIGHT            2
#define IH_TOMOVE          1
#define IH_TORESIZE        2
#define IH_TORESIZEa       2+4096
#define IH_TORESIZEb       2+8192
#define IH_TORESIZEc       2+12288
#define IH_TORESIZEd       2+16384
#define IH_TOMAXIMIZE      4
#define IH_TOMINIMIZE      8
#define IH_TOCLOSE         16
#define IH_TOACTIVE        32
#define IH_TOACTIVE_MOVE   64
#define IH_TORESTORE       128
#define IH_TONONE          256
#define WS_BORDER          1  // Creates a window that has a single border.
#define WS_CAPTION         2  // Creates a window that has a title bar
#define WS_FATFRAME        4  // Creates a window that has a FAT border.
#define WS_DLGFRAME        8  // Creates a window with a double
                              // border but no title.
#define WS_WINDOWID        16 // Creates a window that has the ID on the left upper side.
#define WS_MAXIMIZEBOX     32 // Creates a window that has a Maximize button.
#define WS_MINIMIZEBOX     64 // Creates a window that has a Minimize button.
#define WS_THICKFRAME      128// Creates a window with a thick frame that can
                              // be used to size the window.
#define WS_STANDAR         251
#define WS_NOCLOSEBOX      256
#define WS_SHADOWED        512
#define WS_NOMOVING        1024L
#define WS_MENU            2048L
#define WS_RED             0x1000
#define WS_CYAN            0x2000
#define WS_GRAY            0x3000
#define WS_WHITE           0x4000
#define WS_MENUED          16129L
#define GW_HWNDNEXT        1  // Used by CWnd::GetNextWindow
#define GW_HWNDPREV        2  // Used by CWnd::GetNextWindow
#define SW_HIDE            1  // Hides this window
#define SW_MINIMIZE        2  // Minimizes the active window
#define SW_MAXIMIZE        4  // Maximizes the active window
#define SW_RESTORE         8  // Restores the active window
#define SW_SHOW            16 // Displays the active window on its
                              // current size and position.
#define MB_ICONSTOP        1  // Color of the window:  YELLOW on RED
#define MB_ICONQUESTION    2  // Color of the window:  BLUE on WHITE
#define MB_ICONEXCLAMATION 4  // Color of the window:  YELLOW on BLUE
#define MB_ICONWARNING     8  // Color of the window:  BLACK on WHITE
#define MB_OKCANCEL        16 // Color of the window:  YELLOW on RED
#define MB_YESNO           32 // Color of the window:  BLUE on WHITE
#define MB_YESNOCANCEL     64 // Color of the window:  YELLOW on BLUE
#define MB_OK              128// Color of the window:  BLACK on WHITE
#define WI_NORMAL          1  // Is a Normal window
#define WI_ICONIC          2  // Is an Iconic (Minimized) window
#define WI_ZOOMED          4  // Is a Zoomed (Maximized) window
#define MF_STRING          1  // Contains a pointer to a null-terminated string.
                              // This is the default interpretation.
#define MF_SEPARATOR       2  // The NewItem parameter is ignored (not needed).
#define MF_ENABLED         5  // Enables the menu item so that it can be
                              // selected and restores it from its dimmed state.
#define MF_GRAYED          9  // Disables the menu item so that it cannot be
                              // selected and dims it.
#define BY_COMMAND         1  // Specifies that the parameter gives the command
                              // ID of the existing menu item.
                              // This is the default.
#define BY_POSITION        2  // Specifies that the parameter gives the position
                              // of the existing menu item.
                              // The first item is at position 0.

#define MAXMEM 61
#define MAXCAMPOS 25

#define BOOL unsigned char
#define UNIT unsigned int
#define DWORD unsigned long
#define STRING char*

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
extern int pila[MAXMEM];
extern int tope;

void Terminate(char Code);

class lista {
  struct nodo {
    int numero;
    char dato1[41];
    char dato2[41];
    unsigned long dato3;
    int dato4;
    struct date fecha;
    nodo *left, *right;
  };
  typedef nodo *LISTPTR;
  LISTPTR actual;
public:
  lista() { actual=NULL; }
  int insert(char *dato1="", char *dato2="", unsigned long dato3=0, int dato4=0, struct date *fecha=0);
  int remove(int numero);
  void muestra(int numero, unsigned char far *Contenido);
  int showB(int y, unsigned char far *Contenido);
  int show(int y, unsigned char far *Contenido);
  int busca(int numero);
  int cuenta();
};
class tree {
  int y;
  struct nodo {
    int numero;
    char nombre[41];
    char addr[41];
    lista facturas;
    nodo *left, *right;
  };
public:  typedef nodo *TREEPTR;
private: TREEPTR raiz;
public:
  int clientes;
  tree() { raiz=NULL; clientes=1; }
  TREEPTR insert(char *nombre, char *addr="");
  TREEPTR maketree(char *nombre, char *addr);
  TREEPTR busca(int numero);
  TREEPTR busca(TREEPTR tree, int numero);
  int orden(TREEPTR tree, unsigned char far *Contenido);
  int orden2(TREEPTR tree, unsigned char far *Contenido);
  void show(unsigned char far *Contenido);
  void show_facturas(unsigned char far *Contenido);
  int cuenta(TREEPTR tree);

};

class Nodo {
public:
  int *BLK;
  int _size;
  int _bytes;
  int _tipo;
  char _name[20];
  Nodo *Next;
  Nodo *Prev;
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
  Nodo( int tipo, char *Name, int size, int bytes );
  Nodo( void );
  ~Nodo( void );
};

class OBJ
{
  protected:
    unsigned char *screen;
    int BGColor, FGColor, FGColorSecond, BGColorSecond;
    BOOL Activo;
    char Name[NAME_LONG];
  public:
    void Screen( unsigned char *scrn ) { screen = scrn; };
};

class CWnd: public OBJ
{
    int ioX, ioY, BefX, BefY;
    int ioAncho, ioAlto, BefAncho, BefAlto;
    BOOL Enabled;
    UNIT _nCmdShow;
    UNIT _nState;
    UNIT _nID;
    BOOL WndOK;
    BOOL bActiva;
    BOOL bMoving;
    DWORD _dwStyle;
    unsigned char *WndBack;
  public:
    void PaintWindow( unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0) );
    unsigned char *Contenido;
    BOOL FirstMenu;
    int iX, iY;
    int iAncho, iAlto;
    int PlusShadowX,PlusShadowY,PlusX;
    CWnd *NextWnd;
    CWnd *PrevWnd;
    CWnd( void );
    void Turn( BOOL bState,
    unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0) );
    void BM( BOOL bState );
    BOOL IsWindowEnabled( void );
    BOOL EnableWindow( BOOL bEnable = TRUE,
    unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0) );
    BOOL IsIconic( void );
    BOOL IsZoomed( void );
    BOOL IsOK( void );
    BOOL MoveWindow( int x, int y,   // returns TRUE if OK
                     int nWidth=0, int nHeight=0,
                     BOOL bRepaint = TRUE,
    unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0));
    BOOL ShowWindow( UNIT nCmdShow = SW_SHOW,
    unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0) ); // Return:  zero  if Error
    BOOL MessageBox( STRING Text,            // returns zero if there is no
                     STRING Caption = NULL,  // enough memory for the window.
                     UNIT nType = MB_OK );

    BOOL IsWindowVisible( void );
    UNIT GetWindowID( void );
    UNIT IsHere( int x, int y );
    CWnd* GetNextWindow( UNIT nFlag = GW_HWNDNEXT );
    void SetWindowText( STRING String );
    void GetWindowText( STRING rString );
    void GetWndPos( int &x, int &y, int &nWidth, int &nHeight);
    void SetWindowStyle( DWORD dwStyle );
    void SetWindowID( UNIT nID );
    void Display( unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0) );
    ~CWnd( void );
};

class CMenu: public OBJ
{
    UNIT _nID;
    UNIT _nState;
    UNIT _nLevel;
    char Description[DESC_LONG];
  public:
    CMenu *NextMenu;
    CMenu *PrevMenu;
    char FastKey;
    BOOL Enabled;
    UNIT iBlock;
    UNIT nParent;
    UNIT Align;
    int iX,iY;
    int iAncho, iMenuAlto;
    CMenu( void );
    void PrintItem( void );
    BOOL TurnMenuItem( BOOL On );
    UNIT GetMenuItemID( void );
    UNIT GetMenuLevel( void );
    UNIT GetMenuState( void );
    UNIT IsMenuHere( int x, int y );
    int GetFGColor( void );
    int GetBGColor( void );
    void GetMenuString( STRING rString );
    void GetMenuDescription( STRING rString );
    void SetMenuItemID( UNIT nID );
    void SetMenuLevel( UNIT nLevel );
    void SetMenuState( UNIT nState );
    void SetMenuString( STRING rString );
    void SetMenuDescription( STRING rString );
    ~CMenu( void );
};

struct nodo
{
  int nivel;
  nodo *next;
  nodo *prev;
};

class CDesk: public OBJ
{
    Nodo *NBase;
    Nodo *NTope;
    tree arbol;
    int Campos, Mem;
    int CamposOld, MemOld;
    void Blocks (int Lugar, int Color, char Byte, unsigned char far *screen=(unsigned char *) MK_FP(0xB800, 0) );
/////////////////////////
    UNIT nTopWindow;
    CWnd *WndBase;
    CWnd *WndActiva;
    CMenu *MenuBase;
    CMenu *MenuActivo;
    UNIT ActiveMenuItem, ParentMenuItem;
    UNIT OldParent, OldActive;
    CMenu *MenuActive;
    CMenu *MenuParent;
    BOOL MnuWnd, OnMenu, OnDlg;
    BOOL LOCK;
    BOOL Dif;
    CMenu* IsMenuHere( int x, int y );
    BOOL ParentShow( CMenu *MenuAux );
    BOOL Cascade( void );
    void QueEs(char *tipo, char *nume, char *arreglo, Nodo *NAux);
  public:
    ////////////////////////
    ////////////////////////
    int factura(char *nombre);
    int crea_cliente();
    int crea_factura();
    int borrar_por_numero();

    int consulta_cliente();
    void buscar_por_numero();
    void borrar_por_cliente();
    void buscar_por_cliente();
    tree::TREEPTR buscar_cliente(char *cliente);
    tree::TREEPTR pide_numero(char *cliente, int *nume);
    void mensaje(char *caption, char *mensajeA, char *mensajeB);
    int ask_info(char *caption, char *title, char *title2, char *Q1, char *A1, char *Q2=0, char *A2=0, char *Q3=0, unsigned long *A3=0, char *Q4=0, int *A4=0, struct date *fecha=0);
    BOOL MenuAccion ( UNIT ID );
    CDesk( void );
    BOOL Create( STRING WindowName, // regresa TRUE si se creo
                 DWORD dwStyle,
                 UNIT nID,
                 int x=0, int y=0, int w=0, int h=0 );
    BOOL Destroy( void );   // regresa FALSE si no hay ventanas
    BOOL CreateMenu( UNIT nFlags=MF_ENABLED, UNIT nNewID = 1,
                     STRING NewItem = "&Menu",
                     STRING NewDesc = "Descripcion del menu!",
                     UNIT nLevel = 1, UNIT Align=LEFT );
    BOOL DestroyMenu( UNIT nID, UNIT nFlags=BY_COMMAND );
    BOOL InsertMenu( UNIT nPosition, UNIT nFlags=BY_COMMAND, UNIT nNewID = 1,
                     STRING NewItem = "Menu",
                     STRING NewDesc = "Descripcion del menu!",
                     UNIT nLevel = 1 );
    BOOL MoveMenu( char Where );
    BOOL MenuSearchStuff( int x, int y );
    BOOL AdjustMenuUpTo( UNIT nID );
    UNIT ResetMenu( void );
    void PaintMenu( void );
    CWnd* GetActiveWindow( void );
    CWnd* FindWindow( STRING WindowName );
    BOOL BringWindowToTop( UNIT nID );
    BOOL OnFly( void );
// Menu Functions
    CMenu* GetMenu( void );        // returns a pointer to the window's menu
    BOOL SetMenu( CMenu *pMenu );  // returns nonzero if sucssesful
    void DrawMenuBar( void );
    ~CDesk( void );
};

inline void CWnd::SetWindowText( STRING String ) {
  strcpy(Name, String, NAME_LONG);
}
inline void CWnd::GetWindowText( STRING String ) {
  strcpy(String, Name);
}
inline void CWnd::SetWindowID( UNIT nID ) {
  _nID=nID;
}
inline BOOL CWnd::IsWindowEnabled( void ) {
  return Enabled;
}
inline BOOL CWnd::IsIconic( void ) {
  if(_nState==WI_ICONIC) return TRUE;
  return FALSE;
}
inline BOOL CWnd::IsZoomed( void ) {
  if(_nState==WI_ZOOMED) return TRUE;
  return FALSE;
}
inline BOOL CWnd::IsOK( void ) {
  return WndOK;
}
inline UNIT CWnd::GetWindowID( void ) {
  return _nID;
}
inline void CWnd::BM( BOOL bState )
{
  if(bState!=bMoving) {
    bMoving=bState;
    MouseHide();
    PaintWindow();
    MouseShow();
  }
}
////// M E N U E S /////////
inline UNIT CMenu::GetMenuItemID( void ) {
  return _nID;
}
inline UNIT CMenu::GetMenuLevel( void ) {
  return _nLevel;
}
inline UNIT CMenu::GetMenuState( void ) {
  return _nState;
}
inline void CMenu::GetMenuString( STRING rString ) {
  strcpy(rString, Name);
}
inline void CMenu::GetMenuDescription( STRING rString ) {
  strcpy(rString, Description);
}
inline void CMenu::SetMenuItemID( UNIT nID ) {
  _nID=nID;
}
inline void CMenu::SetMenuLevel( UNIT nLevel ) {
  _nLevel=nLevel;
}
inline void CMenu::SetMenuState( UNIT nState ) {
  _nState=nState;
}
inline void CMenu::SetMenuDescription( STRING rString ) {
  strcpy(Description, rString, DESC_LONG);
}
inline int CMenu::GetFGColor( void ) {
  return FGColor;
}
inline int CMenu::GetBGColor( void ) {
  return BGColor;
}
inline void CMenu::SetMenuString( STRING rString ) {
  strcpy(Name, rString, NAME_LONG);
}
inline CWnd* CDesk::GetActiveWindow( void )
{
  return WndActiva;
}

extern unsigned char far *screen;

#endif //__VENTANAS_H