#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include <math.h>

// Detectar sistema operativo para limpiar pantalla
#ifdef _WIN32
    #define CLEAR "cls"
#else
    #define CLEAR "clear"
#endif

#define PI 3.1415926535
#define TOLERANCIA 0.01

//================= Funciones Utilitarias =================
void limpiarPantalla();
void pausar();
int leerEntero(const char* mensaje);
float leerFloat(const char* mensaje);   

//================= Funciones Menús =================
void menuPrincipal();
void menuAlgebra();
void menuEcuaciones();
void menuCasosFactoreo();
void menuGeometriaClasica();
void menuAreasPerimetros();
void menuArea();
void menuPerimetro();
void menuPitagorasTales();
void menuGeometriaAnalitica();

//================= Funciones Lógicas (Ejercicios) =================
void resolverEcuacionesPrimerGrado();
void resolverEcuacionesSegundoGrado();    

void calcFactorComun(); 
void calcDiferenciaCuadrados();
void calcTCP();

void calcAreaTriangulo();
void calcAreaCirculo();
void calcAreaPoligono();

void calcPerimTriangulo();
void calcPerimCirculo();
void calcPerimPoligono();

void calcAngulosInternos();
void calcPitagoras();   
void calcTales();

void calcDistanciaPuntos();
void calcPendienteRecta();
void ecuacionRectaPuntoPendiente();
void puntoMedioSegmento();

int main() {
    srand(time(NULL)); 
    menuPrincipal();
    return 0;
}

//================= UTILIDADES =================
void limpiarPantalla() {
    system(CLEAR);
}

void pausar() {
    printf("\nPresione ENTER para continuar...");
    while (getchar() != '\n'); 
    getchar(); // Esperar input
}

// Función para leer enteros
int leerEntero(const char* mensaje) {
    int valor;
    int leido = 0;
    do {
        printf("%s", mensaje);
        leido = scanf("%d", &valor);
        if (leido != 1) {
            printf("Error: Ingrese un numero valido.\n");
            while (getchar() != '\n'); // Limpiar buffer
        }
    } while (leido != 1);
    return valor;
}

float leerFloat(const char* mensaje) {
    float valor;
    int leido = 0;
    do {
        printf("%s", mensaje);
        leido = scanf("%f", &valor);
        if (leido != 1) {
            printf("Error: Ingrese un numero valido.\n");
            while (getchar() != '\n');
        }
    } while (leido != 1);
    return valor;
}

//=================MENU PRINCIPAL=================
void menuPrincipal() {
    int opcion;
    do {
        limpiarPantalla();
        printf("==================================\n");
        printf("        SISTEMA MATEMATICO        \n");
        printf("==================================\n");
        printf("1. Algebra y Factoreo\n");
        printf("2. Geometria Clasica (Plana)\n");
        printf("3. Geometria Analitica\n");
        printf("0. Salir\n");
        printf("==================================\n");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: menuAlgebra(); break;
            case 2: menuGeometriaClasica(); break;
            case 3: menuGeometriaAnalitica(); break;
            case 0: printf("\nSaliendo del sistema...\n"); break;
            default: printf("\nOpcion invalida.\n"); pausar();
        }
    } while (opcion != 0);
}

//=================MENU ALGEBRA=================

void menuAlgebra() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- ALGEBRA Y FACTOREO ---\n");
        printf("1. Ecuaciones de 1er y 2do grado\n");
        printf("2. Factoreo basico\n");
        printf("0. Volver\n");
        
        opcion = leerEntero("Seleccione: ");

        switch (opcion) {
            case 1: menuEcuaciones(); break;
            case 2: menuCasosFactoreo(); break;
            case 0: break;
            default: printf("\nOpcion invalida.\n"); pausar();
        }
    } while (opcion != 0);
}

void menuEcuaciones() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- ECUACIONES ---\n");
        printf("1. Ecuaciones de primer grado\n");
        printf("2. Ecuaciones de segundo grado\n");
        printf("0. Volver\n");
        
        opcion = leerEntero("Seleccione: ");

        switch (opcion) {
            case 1: resolverEcuacionesPrimerGrado(); break;
            case 2: resolverEcuacionesSegundoGrado(); break;
            case 0: break;
            default: printf("\nOpcion invalida.\n"); pausar();
        }
    } while (opcion != 0);
}

//=================ECUACIONES DE PRIMER GRADO=================
void resolverEcuacionesPrimerGrado() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int a, b, c, d;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        intentos = 3;

        // ================= GENERAR ECUACION =================
        if (nivel == 1) {
            a = 1;
            b = rand() % 10 + 1;
            c = rand() % 20 + 5;
            respuestaCorrecta = c - b;
        } else if (nivel == 2) {
            a = rand() % 8 + 2;
            b = rand() % 10;
            c = rand() % 30 + 10;
            respuestaCorrecta = (float)(c - b) / a;
        } else {
            a = rand() % 8 + 2;
            d = rand() % 8 + 1;
            while (a == d) d++;
            b = rand() % 10;
            c = rand() % 10;
            respuestaCorrecta = (float)(c - b) / (a - d);
        }

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- ECUACIONES DE PRIMER GRADO | NIVEL %d ---\n\n", nivel);

            if (nivel == 1) {
                printf("Resuelve:\n");
                printf("x + %d = %d\n\n", b, c);
            } else if (nivel == 2) {
                printf("Resuelve:\n");
                printf("%dx + %d = %d\n\n", a, b, c);
            } else {
                printf("Resuelve:\n");
                printf("%dx + %d = %dx + %d\n\n", a, b, c, d);
            }

            printf("Ingrese el valor de x:\n");
            respuestaUsuario = leerFloat("x = ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");

                if (nivel == 1) {
                    printf("1) Resta %d en ambos lados\n", b);
                } else if (nivel == 2) {
                    printf("1) Resta %d en ambos lados\n", b);
                    printf("2) Divide entre %d\n", a);
                } else {
                    printf("1) Lleva todas las x a un solo lado\n");
                    printf("2) Lleva los numeros al otro lado\n");
                    printf("3) Divide entre el coeficiente de x\n");
                }

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("x = %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                } else {
                    printf("\nIntentos restantes: %d\n", intentos);
                }

                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}


//=================ECUACIONES DE SEGUNDO GRADO=================

void resolverEcuacionesSegundoGrado() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int a, b, c;
    float x1, x2, respuestaUsuario;
    float discriminante;

    while (continuar) {
        intentos = 3;

        // ================= GENERAR ECUACION =================
        if (nivel == 1) {
            int r1 = rand() % 5 + 1;
            int r2 = rand() % 5 + 1;
            a = 1;
            b = -(r1 + r2);
            c = r1 * r2;
        } else if (nivel == 2) {
            a = 1;
            b = rand() % 10 - 5;
            c = rand() % 10 - 5;
        } else {
            a = rand() % 5 + 1;
            b = rand() % 20 - 10;
            c = rand() % 20 - 10;
        }

        discriminante = b * b - 4 * a * c;
        if (discriminante < 0) continue;

        x1 = (-b + sqrt(discriminante)) / (2 * a);
        x2 = (-b - sqrt(discriminante)) / (2 * a);

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- ECUACIONES DE SEGUNDO GRADO | NIVEL %d ---\n\n", nivel);

            printf("Resuelve la ecuacion:\n");
            printf("%dx^2 ", a);
            
            if (b >= 0) {
                printf("+ %dx ", b);
            } else {
                printf("- %dx ", -b);
            }

            if (c >= 0) { //evita los signos seguidos +-
                printf("+ %d = 0\n\n", c);
            } else {
                printf("- %d = 0\n\n", -c);
            }

            printf("Formula general:\n");
            printf("x = (-b +/- sqrt(b^2 - 4ac)) / (2a)\n\n");

            respuestaUsuario = leerFloat("Ingrese una solucion (x1 o x2): ");

            if (fabs(respuestaUsuario - x1) < TOLERANCIA || fabs(respuestaUsuario - x2) < TOLERANCIA) {

                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Identifica a = %d, b = %d, c = %d\n", a, b, c);
                printf("2) Calcula el discriminante: b^2 - 4ac\n");
                printf("3) Aplica la formula general\n");
                printf("4) Evalua ambas soluciones\n");

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("x1 = %.2f\n", x1);
                    printf("x2 = %.2f\n", x2);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                } else {
                    printf("\nIntentos restantes: %d\n", intentos);
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//================= Menu de Factores =================

void menuCasosFactoreo() {
    int opcion;
    do {
        limpiarPantalla(); 
        printf("\n--- PRACTICA DE FACTOREO ---\n");
        printf("1. Factor comun\n");
        printf("2. Diferencia de cuadrados\n");
        printf("3. Trinomio cuadrado perfecto\n");
        printf("0. Volver\n");
        
        opcion = leerEntero("Seleccione una opcion: "); 

        switch (opcion) {
            case 1: calcFactorComun(); break;       
            case 2: calcDiferenciaCuadrados(); break; 
            case 3: calcTCP(); break;               
            case 0: break;
            default: printf("\nOpcion invalida.\n"); pausar();
        }
    } while (opcion != 0);
}

//=================FACTOR COMUN CON NIVELES =================

void calcFactorComun() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int a, b, c;

    while (continuar) {
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            a = rand() % 4 + 2;     
            b = rand() % 5 + 1;
            c = rand() % 5 + 1;
        } else if (nivel == 2) {
            a = rand() % 10 + 6;    
            b = rand() % 10 + 1;
            c = rand() % 10 + 1;
        } else {
            a = (rand() % 9 + 2) * (rand() % 2 == 0 ? 1 : -1);   //nums -10...10
            b = rand() % 10 + 1;
            c = rand() % 10 + 1;
        }

        // Evitar factores comunes adicionales
        while (b == c || (b % 2 == 0 && c % 2 == 0) || (b % 3 == 0 && c % 3 == 0)) {
            c = rand() % 10 + 1;
        }

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- FACTOR COMUN | NIVEL %d ---\n\n", nivel);
            printf("Encuentra el factor comun 'a'\n\n");

            printf("Factoriza:\n");
            printf("%dx + %d\n\n", a * b, a * c);

            printf("Forma esperada:\n");
            printf("a(bx + c)\n\n");

            int respA = leerEntero("Ingresa el factor comun (a): ");

            if (respA == a) {
                printf("\n[Exito] Respuesta Correcta!\n");
                printf("Resultado: %d(%dx + %d)\n", a, b, c);

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Observa los coeficientes: %d y %d\n", a * b, a * c);
                printf("2) Busca un numero que divida a ambos\n");
                printf("3) Extrae ese numero como factor comun\n");
                printf("4) Verifica multiplicando\n");

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("%d(%dx + %d)\n", a, b, c);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                } else {
                    printf("\nIntentos restantes: %d\n", intentos);
                }

                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver al menu\n");
        continuar = leerEntero("Seleccione: ");
    }
}


//=================DIFERENCIA DE CUADRADOS CON NIVELES =================

void calcDiferenciaCuadrados() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int raiz;
    long cuadrado;

    while (continuar) {
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            raiz = rand() % 10 + 1;      
        } else if (nivel == 2) {
            raiz = rand() % 20 + 11;     
        } else {
            raiz = rand() % 50 + 20;     
        }

        cuadrado = (long)raiz * raiz;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- DIFERENCIA DE CUADRADOS | NIVEL %d ---\n\n", nivel);
            printf("Recuerda:\n");
            printf("a^2 - b^2 = (a - b)(a + b)\n\n");

            printf("Factoriza:\n");
            printf("x^2 - %ld\n\n", cuadrado);

            int resp = leerEntero("Ingresa el valor de 'a' (raiz cuadrada): ");

            if (resp == raiz) {
                printf("\n[Exito] Respuesta Correcta!\n");
                printf("(x - %d)(x + %d)\n", raiz, raiz);

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Observa que %ld es un cuadrado perfecto\n", cuadrado);
                printf("2) Busca un numero que multiplicado por si mismo de %ld\n", cuadrado);
                printf("3) Ese numero es 'a'\n");
                printf("4) Aplica la formula: x^2 - a^2\n");

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("(x - %d)(x + %d)\n", raiz, raiz);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                } else {
                    printf("\nIntentos restantes: %d\n", intentos);
                }

                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver al menu\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================TRINOMIO CUADRADO PERFECTO CON NIVELES =================

void calcTCP() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int n, b, c;

    while (continuar) {
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            n = rand() % 9 + 1;          
        } else if (nivel == 2) {
            n = rand() % 20 + 10;        
        } else {
            n = (rand() % 15 + 1) * -1;  
        }

        b = 2 * n;
        c = n * n;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- TRINOMIO CUADRADO PERFECTO | NIVEL %d ---\n\n", nivel);
            printf("Recuerda:\n");
            printf("x^2 + bx + c = (x + n)^2\n\n");

            printf("Factoriza:\n");
            
            if (b >= 0) {
                printf("x^2 + %dx + %d\n\n", b, c);
            } else {
                printf("x^2 %dx + %d\n\n", b, c);
            }

            int resp = leerEntero("Ingresa el valor de 'n' (ojo con el signo): ");

            if (resp == n) {
                printf("\n[Exito] Respuesta Correcta!\n");
                if (n > 0) {
                    printf("(x + %d)^2\n", n);
                } else {
                    printf("(x %d)^2\n", n);
                }

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Identifica b y c en el trinomio\n");
                printf("2) En un TCP se cumple: b = 2n\n");
                printf("3) Tambien debe cumplirse: c = n^2\n");
                printf("4) El signo de n depende del signo de b\n");

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    if (n > 0){
                        printf("(x + %d)^2\n", n);
                    } else{
                        printf("(x %d)^2\n", n);
                    }

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                } else {
                    printf("\nIntentos restantes: %d\n", intentos);
                }

                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver al menu\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//================= GEOMETRÍA CLÁSICA =================

void menuGeometriaClasica() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- GEOMETRIA CLASICA ---\n");
        printf("1. Areas y perimetros\n");
        printf("2. Pitagoras y Tales\n");
        printf("3. Angulos internos\n");
        printf("0. Volver\n");
        opcion = leerEntero("Seleccione: ");

        switch (opcion) {
            case 1: menuAreasPerimetros(); break;
            case 2: menuPitagorasTales(); break;
            case 3: calcAngulosInternos(); break;
            case 0: break;
        }
    } while (opcion != 0);
}

void menuAreasPerimetros() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- AREAS O PERIMETROS ---\n");
        printf("1. Areas\n");
        printf("2. Perimetros\n");
        printf("0. Volver\n");
        opcion = leerEntero("Seleccione: ");

        switch (opcion) {
            case 1: menuArea(); break;
            case 2: menuPerimetro(); break;
            case 0: break;
        }
    } while (opcion != 0);
}

//================= ÁREA =================

void menuArea() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- CALCULO DE AREA ---\n");
        printf("1. Triangulo\n");
        printf("2. Circulo\n");
        printf("3. Poligonos regulares (Pentagono, Hexagono...)\n");
        printf("0. Volver\n");
        
        opcion = leerEntero("Seleccione una figura: ");

        switch (opcion) {
            case 1: calcAreaTriangulo(); break;
            case 2: calcAreaCirculo(); break;
            case 3: calcAreaPoligono(); break;
            case 0: break;
            default: printf("\nOpcion invalida.\n"); pausar();
        }
    } while (opcion != 0);
}

//================= PERÍMETRO =================

void menuPerimetro() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- CALCULO DE PERIMETRO ---\n");
        printf("1. Triangulo\n");
        printf("2. Circulo (Circunferencia)\n");
        printf("3. Poligonos regulares\n");
        printf("0. Volver\n");
        
        opcion = leerEntero("Seleccione una figura: ");

        switch (opcion) {
            case 1: calcPerimTriangulo(); break;
            case 2: calcPerimCirculo(); break;
            case 3: calcPerimPoligono(); break;
            case 0: break;
            default: printf("\nOpcion invalida.\n"); pausar();
        }
    } while (opcion != 0);
}

//=================ÁREA TRIANGULOS=================

void calcAreaTriangulo() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    float base, altura;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            base = rand() % 5 + 2;      
            altura = rand() % 5 + 2;
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            base = rand() % 10 + 5;    
            altura = rand() % 10 + 5;
            printf("(Nivel MEDIO)\n");
        } else {
            base = rand() % 20 + 10;    
            altura = rand() % 20 + 10;
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = (base * altura) / 2.0;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- AREA DEL TRIANGULO | NIVEL %d ---\n\n", nivel);
            printf("Base   = %.0f\n", base);
            printf("Altura = %.0f\n\n", altura);
            printf("Formula: Area = (base * altura) / 2\n\n");

            respuestaUsuario = leerFloat("Ingrese el area: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Multiplica la base por la altura\n");
                printf("2) Divide el resultado para 2\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta: %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================ÁREA CIRCULOS=================

void calcAreaCirculo() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    float radio;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            radio = rand() % 4 + 2;    
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            radio = rand() % 8 + 5;    
            printf("(Nivel MEDIO)\n");
        } else {
            radio = rand() % 15 + 10;  
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = PI * radio * radio;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- AREA DEL CIRCULO | NIVEL %d ---\n\n", nivel);
            printf("Radio = %.0f\n\n", radio);
            printf("Formula: Area = PI * radio^2\n\n");

            respuestaUsuario = leerFloat("Ingrese el area: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Eleva el radio al cuadrado\n");
                printf("2) Multiplica el resultado por PI (%.2f)\n", PI);

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta: %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================ÁREA POLIGONOS=================

void calcAreaPoligono() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int lados;
    float lado, apotema;
    float perimetro;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            lados = rand() % 3 + 5;     
            lado = rand() % 4 + 2;      
            apotema = rand() % 3 + 2;   
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            lados = rand() % 4 + 6;    
            lado = rand() % 6 + 4;     
            apotema = rand() % 5 + 4;  
            printf("(Nivel MEDIO)\n");
        } else {
            lados = rand() % 6 + 7;    
            lado = rand() % 10 + 8;     
            apotema = rand() % 8 + 6;   
            printf("(Nivel DIFICIL)\n");
        }

        perimetro = lados * lado;
        respuestaCorrecta = (perimetro * apotema) / 2.0;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- AREA DE POLIGONO REGULAR | NIVEL %d ---\n\n", nivel);
            printf("Numero de lados: %d\n", lados);
            printf("Medida del lado: %.0f\n", lado);
            printf("Apotema: %.0f\n\n", apotema);
            printf("Formula: Area = (Perimetro * Apotema) / 2\n\n");

            respuestaUsuario = leerFloat("Ingrese el area: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Calcula el perimetro: lados × lado\n");
                printf("2) Multiplica el perimetro por el apotema\n");
                printf("3) Divide el resultado para 2\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta: %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================PERÍMETRO TRIANGULOS=================

void calcPerimTriangulo() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    float a, b, c;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            a = rand() % 5 + 2;  
            b = rand() % 5 + 2;
            c = rand() % 5 + 2;
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            a = rand() % 10 + 5; 
            b = rand() % 10 + 5;
            c = rand() % 10 + 5;
            printf("(Nivel MEDIO)\n");
        } else {
            a = rand() % 20 + 10; 
            b = rand() % 20 + 10;
            c = rand() % 20 + 10;
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = a + b + c;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- PERIMETRO DEL TRIANGULO | NIVEL %d ---\n\n", nivel);
            printf("Lado a = %.0f\n", a);
            printf("Lado b = %.0f\n", b);
            printf("Lado c = %.0f\n\n", c);
            printf("Formula: Perimetro = a + b + c\n\n");

            respuestaUsuario = leerFloat("Ingrese el perimetro: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                }else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Suma el lado a con el lado b\n");
                printf("2) Al resultado sumale el lado c\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta: %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================PERÍMETRO CIRCULO=================

void calcPerimCirculo() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    float radio;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            radio = rand() % 4 + 2;   
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            radio = rand() % 8 + 5;   
            printf("(Nivel MEDIO)\n");
        } else {
            radio = rand() % 15 + 10; 
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = 2 * PI * radio;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- PERIMETRO DEL CIRCULO | NIVEL %d ---\n\n", nivel);
            printf("Radio = %.0f\n\n", radio);
            printf("Formula: Perimetro = 2 * PI * radio\n\n");

            respuestaUsuario = leerFloat("Ingrese el perimetro: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Multiplica el radio por 2\n");
                printf("2) Multiplica el resultado por PI (%.2f)\n", PI);

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta: %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================PERÍMETRO POLIGONOS=================

void calcPerimPoligono() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int lados;
    float lado;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            lados = rand() % 3 + 5; 
            lado  = rand() % 4 + 2;   
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            lados = rand() % 4 + 6;   
            lado  = rand() % 6 + 4;   
            printf("(Nivel MEDIO)\n");
        } else {
            lados = rand() % 6 + 7;  
            lado  = rand() % 10 + 8; 
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = lados * lado;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- PERIMETRO DE POLIGONO REGULAR | NIVEL %d ---\n\n", nivel);
            printf("Numero de lados = %d\n", lados);
            printf("Medida del lado = %.0f\n\n", lado);
            printf("Formula: Perimetro = lados * lado\n\n");

            respuestaUsuario = leerFloat("Ingrese el perimetro: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Identifica el numero de lados: %d\n", lados);
                printf("2) Multiplica por la medida del lado: %.0f\n", lado);

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta: %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================MENU PITAGORAS DE TALES=================

void menuPitagorasTales() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- PITAGORAS Y TALES ---\n");
        printf("1. Teorema de Pitagoras (Calculo Hipotenusa)\n");
        printf("2. Teorema de Tales\n");
        printf("0. Volver\n");
        opcion = leerEntero("Seleccione: ");
        switch (opcion) {
            case 1: calcPitagoras(); break;
            case 2: calcTales(); break;
        }
    } while (opcion != 0);
}

//=================TEOREMA DE PITAGORAS=================

void calcPitagoras() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    float catetoA, catetoB;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            catetoA = rand() % 5 + 3;  
            catetoB = rand() % 5 + 3;
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            catetoA = rand() % 10 + 6; 
            catetoB = rand() % 10 + 6;
            printf("(Nivel MEDIO)\n");
        } else {
            catetoA = rand() % 20 + 10; 
            catetoB = rand() % 20 + 10;
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = sqrt(catetoA * catetoA + catetoB * catetoB);

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- TEOREMA DE PITAGORAS | NIVEL %d ---\n\n", nivel);
            printf("Cateto A = %.0f\n", catetoA);
            printf("Cateto B = %.0f\n\n", catetoB);
            printf("Formula: c = sqrt(a^2 + b^2)\n\n");

            printf("Nota: Ingrese el resultado en decimal si es necesario.\n\n");
            respuestaUsuario = leerFloat("Ingrese la hipotenusa (c): ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Eleva al cuadrado ambos catetos\n");
                printf("2) Suma los cuadrados\n");
                printf("3) Saca la raiz cuadrada del resultado\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta: %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================TEOREMA DE TALES=================

void calcTales() {

    int nivel = 1;
    int intentos;
    int continuar = 1;

    float a, b, c;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR EJERCICIO =================
        if (nivel == 1) {
            a = rand() % 5 + 2;
            b = rand() % 5 + 2;
            c = rand() % 5 + 2;
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            a = rand() % 10 + 5;
            b = rand() % 10 + 5;
            c = rand() % 10 + 5;
            printf("(Nivel MEDIO)\n");
        } else {
            a = rand() % 20 + 10; 
            b = rand() % 20 + 10;
            c = rand() % 20 + 10;
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = (b * c) / a;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- TEOREMA DE TALES | NIVEL %d ---\n\n", nivel);
            printf("Planteamiento:\n");
            printf("a / b = c / x\n\n");

            printf("Datos:\n");
            printf("a = %.0f\n", a);
            printf("b = %.0f\n", b);
            printf("c = %.0f\n\n", c);

            printf("Nota: Ingrese el resultado en decimal si es necesario.\n\n");
            respuestaUsuario = leerFloat("Ingrese el valor de x: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Aplica producto cruzado\n");
                printf("2) a * x = b * c\n");
                printf("3) x = (b * c) / a\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("x = %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================CALCULO DE ANGULOS INTERNOS=================

void calcAngulosInternos() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int lados;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR POLIGONO =================
        if (nivel == 1) {
            lados = rand() % 3 + 5;  
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            lados = rand() % 4 + 6;  
            printf("(Nivel MEDIO)\n");
        } else {
            lados = rand() % 6 + 7;  
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = ((float)(lados - 2) * 180) / lados;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- ANGULOS INTERNOS | NIVEL %d ---\n\n", nivel);
            printf("Poligono regular de %d lados\n\n", lados);

            printf("Formula:\n");
            printf("Angulo interno = (n - 2) * 180 / n\n");
            printf("\nIngrese el resultado en grados (use decimales si es necesario)\n\n");

            respuestaUsuario = leerFloat("Ingrese el angulo interno: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Resta 2 al numero de lados: %d - 2\n", lados);
                printf("2) Multiplica por 180\n");
                printf("3) Divide el resultado entre %d\n", lados);

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("Angulo interno = %.2f grados\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//================= GEOMETRÍA ANALÍTICA =================

void menuGeometriaAnalitica() {
    int opcion;
    do {
        limpiarPantalla();
        printf("\n--- GEOMETRIA ANALITICA ---\n");
        printf("1. Distancia entre dos puntos en el plano cartesiano\n");
        printf("2. Pendiente de la recta\n");
        printf("3. Ecuacion de la recta(punto pendiente)\n");
        printf("4. Punto medio de un segmento\n");
        printf("0. Volver\n");
        opcion = leerEntero("Seleccione: ");

        switch (opcion) {
            case 1: calcDistanciaPuntos(); break; 
            case 2: calcPendienteRecta(); break;
            case 3: ecuacionRectaPuntoPendiente(); break; 
            case 4: puntoMedioSegmento(); break;
            case 0: break;
        }
    } while (opcion != 0);
}

//=================DISTANCIA ENTRE PUNTOS=================

void calcDistanciaPuntos() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    int x1, y1, x2, y2;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR PUNTOS =================
        if (nivel == 1) {
            x1 = rand() % 5;
            y1 = rand() % 5;
            x2 = rand() % 5;
            y2 = rand() % 5;
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            x1 = rand() % 11 - 5;
            y1 = rand() % 11 - 5;
            x2 = rand() % 11 - 5;
            y2 = rand() % 11 - 5;
            printf("(Nivel MEDIO)\n");
        } else {
            x1 = rand() % 21 - 10;
            y1 = rand() % 21 - 10;
            x2 = rand() % 21 - 10;
            y2 = rand() % 21 - 10;
            printf("(Nivel DIFICIL)\n");
        }

        respuestaCorrecta = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- DISTANCIA ENTRE DOS PUNTOS | NIVEL %d ---\n\n", nivel);
            printf("Punto A (x1, y1) = (%d, %d)\n", x1, y1);
            printf("Punto B (x2, y2) = (%d, %d)\n\n", x2, y2);

            printf("Formula:\n");
            printf("d = sqrt((x2 - x1)^2 + (y2 - y1)^2)\n");
            printf("\nNota: Ingrese el resultado en decimal si es necesario.\n\n");

            respuestaUsuario = leerFloat("Ingrese la distancia: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Resta las coordenadas: (x2 - x1) y (y2 - y1)\n");
                printf("2) Eleva cada resta al cuadrado\n");
                printf("3) Suma los resultados\n");
                printf("4) Saca la raiz cuadrada\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("d = %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================PENDIENTE DE LA RECTA=================

void calcPendienteRecta() {

    int nivel = 1;
    int intentos;
    int continuar = 1;

    int x1, y1, x2, y2;
    float respuestaCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR PUNTOS =================
        do {
            if (nivel == 1) {
                x1 = rand() % 5;
                y1 = rand() % 5;
                x2 = rand() % 5;
                y2 = rand() % 5;
                printf("(Nivel FACIL)\n");
            } else if (nivel == 2) {
                x1 = rand() % 11 - 5;
                y1 = rand() % 11 - 5;
                x2 = rand() % 11 - 5;
                y2 = rand() % 11 - 5;
                printf("(Nivel MEDIO)\n");
            } else {
                x1 = rand() % 21 - 10;
                y1 = rand() % 21 - 10;
                x2 = rand() % 21 - 10;
                y2 = rand() % 21 - 10;
                printf("(Nivel DIFICIL)\n");
            }
        } 
        while (x2 == x1); // evita división entre cero

        respuestaCorrecta = (float)(y2 - y1) / (float)(x2 - x1);

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- PENDIENTE DE LA RECTA | NIVEL %d ---\n\n", nivel);
            printf("Punto A (x1, y1) = (%d, %d)\n", x1, y1);
            printf("Punto B (x2, y2) = (%d, %d)\n\n", x2, y2);

            printf("Formula:\n");
            printf("m = (y2 - y1) / (x2 - x1)\n");
            printf("\nNota: Ingrese el resultado en decimal si es necesario.\n\n");

            respuestaUsuario = leerFloat("Ingrese la pendiente m: ");

            if (fabs(respuestaUsuario - respuestaCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Resta las ordenadas: y2 - y1 = %d - %d\n", y2, y1);
                printf("2) Resta las abscisas: x2 - x1 = %d - %d\n", x2, x1);
                printf("3) Divide ambos resultados\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("m = %.2f\n", respuestaCorrecta);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================PUNTO PENDIENTE=================

void ecuacionRectaPuntoPendiente() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    float x1, y1, x2, y2;
    float pendienteCorrecta, respuestaUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // ================= GENERAR PUNTOS =================
        if (nivel == 1) {
            x1 = rand() % 5 + 1;
            y1 = rand() % 5 + 1;
            x2 = x1 + (rand() % 5 + 1);
            y2 = y1 + (rand() % 5 + 1);
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            x1 = rand() % 10 - 5;
            y1 = rand() % 10 - 5;
            x2 = x1 + (rand() % 8 + 2);
            y2 = y1 + (rand() % 8 - 4);
            printf("(Nivel MEDIO)\n");
        } else {
            x1 = rand() % 20 - 10;
            y1 = rand() % 20 - 10;
            x2 = x1 + (rand() % 15 + 1);
            y2 = y1 + (rand() % 15 - 7);
            printf("(Nivel DIFICIL)\n");
        }

        pendienteCorrecta = (y2 - y1) / (x2 - x1);

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- ECUACION DE LA RECTA | NIVEL %d ---\n\n", nivel);

            printf("Punto 1: (%.0f , %.0f)\n", x1, y1);
            printf("Punto 2: (%.0f , %.0f)\n\n", x2, y2);

            printf("Formula de la pendiente:\n");
            printf("m = (y2 - y1) / (x2 - x1)\n");
            printf("\nIngrese la pendiente (use decimales si es necesario)\n\n");

            respuestaUsuario = leerFloat("Ingrese m: ");

            if (fabs(respuestaUsuario - pendienteCorrecta) < TOLERANCIA) {
                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Resta y2 - y1 : %.0f - %.0f\n", y2, y1);
                printf("2) Resta x2 - x1 : %.0f - %.0f\n", x2, x1);
                printf("3) Divide ambos resultados\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("m = %.2f\n", pendienteCorrecta);

                    printf("\nEcuacion punto-pendiente:\n");
                    printf("y - %.0f = %.2f(x - %.0f)\n", y1, pendienteCorrecta, x1);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}

//=================PUNTO MEDIO DE UN SEGMENTO=================

void puntoMedioSegmento() {
    int nivel = 1;
    int intentos;
    int continuar = 1;

    float x1, y1, x2, y2;
    float xmCorrecto, ymCorrecto;
    float xmUsuario, ymUsuario;

    while (continuar) {
        limpiarPantalla();
        intentos = 3;

        // =============== GENERAR PUNTOS =================
        if (nivel == 1) {
            x1 = rand() % 6 + 1;
            y1 = rand() % 6 + 1;
            x2 = rand() % 6 + 1;
            y2 = rand() % 6 + 1;
            printf("(Nivel FACIL)\n");
        } else if (nivel == 2) {
            x1 = rand() % 10 - 5;
            y1 = rand() % 10 - 5;
            x2 = rand() % 10 - 5;
            y2 = rand() % 10 - 5;
            printf("(Nivel MEDIO)\n");
        } else {
            x1 = rand() % 20 - 10;
            y1 = rand() % 20 - 10;
            x2 = rand() % 20 - 10;
            y2 = rand() % 20 - 10;
            printf("(Nivel DIFICIL)\n");
        }

        xmCorrecto = (x1 + x2) / 2.0;
        ymCorrecto = (y1 + y2) / 2.0;

        // ================= INTENTOS =================
        while (intentos > 0) {
            limpiarPantalla();
            printf("--- PUNTO MEDIO DE UN SEGMENTO | NIVEL %d ---\n\n", nivel);

            printf("Punto A: (%.0f , %.0f)\n", x1, y1);
            printf("Punto B: (%.0f , %.0f)\n\n", x2, y2);

            printf("Formula:\n");
            printf("Xm = (x1 + x2) / 2\n");
            printf("Ym = (y1 + y2) / 2\n\n");

            xmUsuario = leerFloat("Ingrese Xm: ");
            ymUsuario = leerFloat("Ingrese Ym: ");

            if (fabs(xmUsuario - xmCorrecto) < TOLERANCIA && fabs(ymUsuario - ymCorrecto) < TOLERANCIA) {

                printf("\n[Exito] Respuesta Correcta!\n");

                if (nivel < 3) {
                    nivel++;
                    printf("¡Subes al Nivel %d!\n", nivel);
                } else {
                    printf("\nFELICIDADES!!!\n");
                    printf("Has completado todos los niveles de este tema.\n");
                    printf("Regresando al menu...\n");
                    pausar();
                    return; 
                }
                break;
            } else {
                intentos--;

                printf("\n[Incorrecto]\n");
                printf("Retroalimentacion:\n");
                printf("1) Suma las coordenadas x: %.0f + %.0f\n", x1, x2);
                printf("2) Divide el resultado para 2\n");
                printf("3) Repite el proceso para y\n");

                printf("\nIntentos restantes: %d\n", intentos);

                if (intentos == 0) {
                    printf("\nRespuesta correcta:\n");
                    printf("M(%.2f , %.2f)\n", xmCorrecto, ymCorrecto);

                    if (nivel > 1) {
                        nivel--;
                        printf("Bajas al nivel %d.\n", nivel);
                    }
                }
                pausar();
            }
        }

        printf("\n1. Siguiente ejercicio\n0. Volver\n");
        continuar = leerEntero("Seleccione: ");
    }
}