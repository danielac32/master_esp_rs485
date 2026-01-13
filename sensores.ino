/*------------------------------------------------------------------------
 * xsh_sensores - Lectura de sensores de plantas
 *------------------------------------------------------------------------
 */
int xsh_sensores(int nargs, char *args[])
{
    printf("Comando sensores: Lectura de sensores de plantas\n");
    printf("Uso: sensores [status|planta1|planta2|todas|historial]\n");
    
    if (nargs == 1) {
        printf("Sensor 1: Humedad=80%%, Temp=23°C, Salud=90%%\n");
        printf("Sensor 2: Humedad=75%%, Temp=24°C, Salud=85%%\n");
        return 0;
    }
    
    return 0;
}
