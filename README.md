# Sistema Matemático Interactivo

Un programa educativo en C diseñado para ayudar a estudiantes a practicar y aprender matemáticas de forma interactiva, con ejercicios de diferentes niveles y retroalimentación inmediata.

## Características

### 📚 Temas Cubiertos

- **Álgebra y Factoreo**
  - Ecuaciones de primer grado (3 niveles)
  - Ecuaciones de segundo grado (3 niveles)
  - Factor común
  - Diferencia de cuadrados
  - Trinomio cuadrado perfecto

- **Geometría Clásica**
  - Áreas: triángulos, círculos, polígonos regulares
  - Perímetros: triángulos, círculos, polígonos regulares
  - Teorema de Pitágoras
  - Teorema de Tales
  - Ángulos internos

- **Geometría Analítica**
  - Distancia entre puntos
  - Pendiente de recta
  - Ecuación de recta (punto-pendiente)
  - Punto medio de segmento

### 🎮 Sistema de Niveles

- Cada tema tiene **3 niveles de dificultad**
- Progresión automática al resolver correctamente
- Retroalimentación detallada en caso de error
- Hasta 3 intentos por ejercicio

### 💻 Características Técnicas

- Interfaz de menú intuitiva
- Compatibilidad multiplataforma (Windows/Linux/Mac)
- Validación de entrada robusta
- Generación aleatoria de ejercicios
- Sistema de retroalimentación educativa

## 📋 Requisitos

- Compilador C (gcc, clang, MSVC)
- Librería estándar de C
- Terminal/Consola

## 🔧 Compilación

```bash
gcc interfas_sistema_matematico.c -o sistema_matematico -lm
```

**Nota**: El flag `-lm` es necesario en sistemas Unix/Linux para vincular la librería matemática.

## ▶️ Ejecución

```bash
./sistema_matematico        # Linux/Mac
sistema_matematico.exe      # Windows
```

## 🎯 Estructura del Código

- **Funciones Utilitarias**: Limpieza de pantalla, lectura de entrada, pausa
- **Menús Interactivos**: Navegación jerárquica entre temas
- **Funciones de Ejercicios**: Lógica educativa con generación de problemas
- **Validación de Respuestas**: Comprobación y retroalimentación

## 🚀 Próximos Pasos (Roadmap)

- [ ] Versión web usando HTML/CSS/JavaScript
- [ ] Aplicación móvil (React Native)
- [ ] Sistema de puntuación y estadísticas
- [ ] Base de datos de usuarios
- [ ] Más temas matemáticos
- [ ] Gráficos visuales para conceptos geométricos
- [ ] Gamificación con logros y medallas

## 📝 Notas de Desarrollo

Este proyecto es un prototipo educativo. Se puede expandir significativamente para crear:
- Una plataforma web completa de educación matemática
- Un juego educativo interactivo
- Una aplicación móvil para estudiantes

## 👨‍💻 Autor

Desarrollado como proyecto educativo de Algoritmos

## 📄 Licencia

Libre para uso educativo y personal
