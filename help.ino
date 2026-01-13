
/*------------------------------------------------------------------------
 * xsh_help - Muestra información de ayuda para todos los comandos
 *------------------------------------------------------------------------
 */
int xsh_help(int nargs, char *args[])
{
    /* Si se especifica un comando específico, mostrar ayuda detallada */
    if (nargs > 1) {
        char *comando = args[1];
        
        if (strcmp(comando, "condamb") == 0) {
            printf("\nAYUDA DETALLADA: condamb\n");
            printf("Control de condiciones ambientales\n");
            printf("Uso: condamb [opcion]\n");
            printf("Opciones:\n");
            printf("  status       - Muestra estado actual\n");
            printf("  temp [valor] - Ajusta temperatura objetivo\n");
            printf("  hum [valor]  - Ajusta humedad objetivo\n");
            printf("  luz [valor]  - Ajusta nivel de iluminación\n");
            printf("  vent [valor] - Control de ventilación\n");
            return 0;
        }
        else if (strcmp(comando, "tansolnut") == 0) {
            printf("\nAYUDA DETALLADA: tansolnut\n");
            printf("Control del tanque de solución nutritiva\n");
            printf("Uso: tansolnut [opcion]\n");
            printf("Opciones:\n");
            printf("  status       - Muestra estado actual\n");
            printf("  ph [valor]   - Ajusta pH objetivo\n");
            printf("  ce [valor]   - Ajusta conductividad eléctrica\n");
            printf("  nivel        - Muestra nivel del tanque\n");
            printf("  ajustar      - Inicia ajuste automático\n");
            return 0;
        }
        else if (strcmp(comando, "bombas") == 0) {
            printf("\nAYUDA DETALLADA: bombas\n");
            printf("Control de bombas del sistema\n");
            printf("Uso: bombas [opcion]\n");
            printf("Opciones:\n");
            printf("  status       - Muestra estado de bombas\n");
            printf("  on [bomba]   - Enciende bomba específica\n");
            printf("  off [bomba]  - Apaga bomba específica\n");
            printf("  timer [seg]  - Programa temporizador\n");
            return 0;
        }
        /* Agregar más comandos específicos según necesites */
    }
    
    /* Mostrar ayuda general */
    printf("\n=== SISTEMA DE CONTROL HIDROPONICO - COMANDOS DISPONIBLES ===\n\n");
   
    printf("CONTROL AMBIENTAL:\n");
    printf("  condamb        Condiciones ambientales (temp, hum, luz)\n");
    printf("  co2            Control de niveles de CO2\n\n");
    
    printf("SISTEMA DE NUTRICION:\n");
    printf("  tansolnut      Tanque solución nutritiva\n");
    printf("  bombas         Control de bombas\n");
    printf("  sismadres      Sistema de soluciones madres\n\n");
    
    printf("ANALISIS Y MONITOREO:\n");
    printf("  cromatografia  Análisis cromatográfico\n");
    printf("  sensores       Sensores de plantas\n\n");
    
    printf("SISTEMA:\n");
    printf("  help [comando] Muestra ayuda general o específica\n\n");
    
    printf("EJEMPLOS DE USO:\n");
    printf("  condamb status       # Ver estado ambiental\n");
    printf("  tansolnut ph 6.5     # Ajustar pH a 6.5\n");
    printf("  bombas on bomba_a    # Encender bomba A\n");
    printf("  help condamb         # Ayuda específica\n\n");
    
    return 0;
}
