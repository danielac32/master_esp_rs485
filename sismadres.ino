/*------------------------------------------------------------------------
 * xsh_sismadres - Control del sistema de soluciones madres
 *------------------------------------------------------------------------
 */
int xsh_sismadres(int nargs, char *args[])
{
    printf("Comando sismadres: Sistema de soluciones madres A y B\n");
    printf("Uso: sismadres [status|nivel|concentracion|mezclar]\n");
    
    if (nargs == 1) {
        printf("Solución A: 60%%, Solución B: 75%%\n");
        printf("Concentración A: 100X, Concentración B: 100X\n");
        return 0;
    }
    
    return 0;
}
