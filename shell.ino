#include "shell.h"

#define NULLCH       '\0'      // Caracter nulo para terminar cadenas
#define OK  ( 1)    /* normal system call return    */
#define SYSERR  (-1)    /* system call failed     */
#define EOF (-2)    /* End-of-file (usually from read)  */
#define TIMEOUT (-3)    /* system call timed out    */

int lexan(char *line, int len, char *tokbuf, int *tlen, int tok[], int toktyp[]) {
  char quote;                  // Caracter para cadena entre comillas
  uint32_t ntok = 0;           // Número de tokens encontrados
  char *p = line;              // Puntero que recorre la línea de entrada
  int tbindex = 0;             // Índice en el buffer de tokens
  char ch;                     // Caracter actual de la línea

  // Mientras no llegue al final de la línea
  while ((*p != NULLCH) && (*p != SH_NEWLINE)) {
    if (ntok >= SHELL_MAXTOK) {  // Si excede el número máximo de tokens
      return -1;  // Error, demasiados tokens
    }

    // Saltar los espacios en blanco
    while ((*p == SH_BLANK) || (*p == SH_TAB)) {
      p++;
    }

    ch = *p;
    if ((ch == SH_NEWLINE) || (ch == NULLCH)) {
      *tlen = tbindex;
      return ntok;
    }

    tok[ntok] = tbindex;   // Guardar la posición del token en el buffer

    // Comprobamos el tipo de carácter (amper, comillas, etc.)
    switch (ch) {
      case SH_AMPER:
        toktyp[ntok] = SH_TOK_AMPER;
        tokbuf[tbindex++] = ch;
        tokbuf[tbindex++] = NULLCH;
        ntok++;
        p++;
        continue;

      default:
        toktyp[ntok] = SH_TOK_OTHER;
    }

    // Manejar cadenas entre comillas
    if ((ch == SH_SQUOTE) || (ch == SH_DQUOTE)) {
      quote = ch;  // Guardar el tipo de comilla
      p++;  // Avanzamos para pasar la comilla inicial

      // Copiar la cadena entre comillas
      while (((ch = *p++) != quote) && (ch != SH_NEWLINE) && (ch != NULLCH)) {
        tokbuf[tbindex++] = ch;
      }
      if (ch != quote) {
        return -1;  // Error, faltó la comilla de cierre
      }

      tokbuf[tbindex++] = NULLCH;  // Terminamos el token
      ntok++;
      continue;
    }

    // Manejar otros tokens
    tokbuf[tbindex++] = ch;  // Colocamos el primer caracter en el buffer
    p++;

    // Copiar el resto del token
    while (((ch = *p) != SH_NEWLINE) && (ch != NULLCH) &&
           (ch != SH_BLANK) && (ch != SH_TAB) &&
           (ch != SH_AMPER) && (ch != SH_SQUOTE) && (ch != SH_DQUOTE)) {
      tokbuf[tbindex++] = ch;
      p++;
    }

    // Verificamos si el token termina correctamente
    if ((ch == SH_SQUOTE) || (ch == SH_DQUOTE) || (ch == SH_AMPER)) {
      return -1;  // Error, comillas no cerradas o token mal terminado
    }

    tokbuf[tbindex++] = NULLCH;  // Terminamos el token
    ntok++;
  }

  *tlen = tbindex;
  return ntok;
}

buf_t path, curdir;
//void *setupStackFromShell(void *stackaddr, void *procaddr, void *retaddr, uint nargs, char *args[]);


void update_path(){
  strcpy(path, curdir);
}

char* full_path(const char* name) {
    if (name == NULL)
        return NULL;
    if (name[0] == '/') {
        strcpy(path, name);
        return path;
    }
    if (strncmp(name, "./", 2) == 0)
        name += 2;
    strcpy(path, curdir);
    if (strncmp(name, "../", 3) != 0) {
        if (name[0])
            strcat(path, name);
    } else {
        name += 3; // root doen't have a parent
        char* cp = strrchr(path, '/');
        if (cp != NULL)
            *cp = 0;
        cp = strrchr(path, '/');
        if (cp != NULL)
            *(cp + 1) = 0;
        strcat(path, name);
    }
    return path;
}


/*
condicion ambiental
tanque solucion nutritiva y bombas
sistema solucion madres
co2
cromatografia
sensores matas*/

/*
"condamb" - Condición ambiental (abreviado para mantener consistencia)

"tansolnut" - Tanque solución nutritiva (abreviado)

"bombas" - Bombas (igual como lo solicitaste)

"sismadres" - Sistema solución madres (abreviado)

"co2" - CO2 (igual como lo solicitaste)

"cromatografia" - Cromatografía (completo)

"sensores" - Sensores matas (simplificado a "sensores")
 */

const  struct  cmdent  cmdtab[] = {
  {"condamb",       true, xsh_condamb},
  {"tansolnut",     true, xsh_tansolnut},
  {"bombas",        true, xsh_bombas},
  {"sismadres",     true, xsh_sismadres},
  {"co2",           true, xsh_co2},
  {"cromatografia", true, xsh_cromatografia},
  {"sensores",      true, xsh_sensores},
  {"help",          true, xsh_help}
};

uint32_t  ncmd = sizeof(cmdtab) / sizeof(struct cmdent);



int readBytes(char *buffer,int length){
  int count = 0;
  while (count < length) {
    int c = Serial.read();
    if (c < 0) break;
    *buffer++ = (char)c;
    count++;
  }
  buffer[count]='\0';
  return count;
}




void shell(void *pvParameters) {


   char buf[SHELL_BUFLEN];  /* Input line (large enough for */
  int len;      /* Length of line read    */
  char  tokbuf[SHELL_BUFLEN + /* Buffer to hold a set of  */
      SHELL_MAXTOK];  /* Contiguous null-terminated */
  int tlen;     /* Current length of all data */
          /*   in array tokbuf    */
  int tok[SHELL_MAXTOK];  /* Index of each token in */
  int toktyp[SHELL_MAXTOK]; /* Type of each token in tokbuf */
  int ntok;     /* Number of tokens on line */
  int child;      /* Process ID of spawned child  */
  bool backgnd;    /* Run command in background? */
  char  *outname, *inname;  /* Pointers to strings for file */
          /*   names that follow > and <  */
  int stdinput, stdoutput;  /* Descriptors for redirected */
          /*   input and output   */
  int i;      /* Index into array of tokens */
  int j;      /* Index into array of commands */
  int msg;      /* Message from receive() for */
          /*   child termination    */
  int tmparg;     /* Address of this var is used  */
          /*   when first creating child  */
          /*   process, but is replaced */
  char  *src, *cmp;   /* Pointers used during name  */
          /*   comparison     */
  bool diff;     /* Was difference found during  */
  char  *args[SHELL_MAXTOK];  /* Argument vector passed to  */
          /*   builtin commands   */
    
   
   strcpy(path, "/");
   strcpy(curdir, path);
    

 /* printf( "\n\n%s%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n%s\n",
    SHELL_BAN0,SHELL_BAN1,SHELL_BAN2,SHELL_BAN3,SHELL_BAN4,
    SHELL_BAN5,SHELL_BAN6,SHELL_BAN7,SHELL_BAN8,SHELL_BAN9,SHELL_BAN10);

  printf("%s\n\n", SHELL_STRTMSG);*/
    
  while(1) {
     printf("%s",SHELL_PROMPT);

         
       
   //len = read(dev, buf, sizeof(buf));
        while(!Serial.available()){
               //yield();
        }
        while(Serial.available()){
             len = readBytes(buf,sizeof(buf));
        }

    /* Exit gracefully on end-of-file */

    if (len == EOF) {
      break;
    }

    /* If line contains only NEWLINE, go to next line */

    if (len <= 1) {
      continue;
    }

    buf[len] = SH_NEWLINE;  /* terminate line */
    /* Parse input line and divide into tokens */
    ntok = lexan(buf, len, tokbuf, &tlen, tok, toktyp);

    if (ntok == SYSERR) {
      printf("%s\n", SHELL_SYNERRMSG);
      continue;
    }

    /* If line is empty, go to next input line */

    if (ntok == 0) {
      printf( "\n");
      continue;
    }

    /* If last token is '&', set background */

    if (toktyp[ntok-1] == SH_TOK_AMPER) {
      ntok-- ;
      tlen-= 2;
      backgnd = true;
    } else {
      backgnd = false;
    }

    /* Verify remaining tokens are type "other" */

    for (i=0; i<ntok; i++) {
      if (toktyp[i] != SH_TOK_OTHER) {
        break;
      }
    }
    if ((ntok == 0) || (i < ntok)) {
      printf( SHELL_SYNERRMSG);
      continue;
    }

    //stdinput = stdoutput = dev;

    /* Lookup first token in the command table */

    for (j = 0; j < ncmd; j++) {
      src = cmdtab[j].cname;
      cmp = tokbuf;
      diff = false;
      while (*src != NULLCH) {
        if (*cmp != *src) {
          diff = true;
          break;
        }
        src++;
        cmp++;
      }
      if (diff || (*cmp != NULLCH)) {
        continue;
      } else {
        break;
      }
    }

    /* Handle command not found */

    if (j >= ncmd) {
      printf( "command %s not found\n", tokbuf);
      continue;
    }

    /* Handle built-in command */
        for (i=0; i<ntok; i++) {
            args[i] = &tokbuf[tok[i]];
        }

    if (cmdtab[j].cbuiltin) { /* No background or redirect. */
      if (backgnd){
       printf( SHELL_BGERRMSG);
        continue;
      } else {
        /* Set up arg vector for call */

        //for (i=0; i<ntok; i++) {
        //  args[i] = &tokbuf[tok[i]];
        //}

        /* Call builtin shell function */

        if ((*cmdtab[j].cfunc)(ntok, args)
              == SHELL_EXIT) {
          break;
        }
      }
      continue;
    }
  }
}
