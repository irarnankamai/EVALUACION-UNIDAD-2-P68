#include <iostream>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <fstream>
#include <vector>
#include <filesystem>
#include <opencv2/core/core.hpp>          // Definiciones base
#include <opencv2/imgcodecs/imgcodecs.hpp> // Lectura y escritura de imágenes
#include <opencv2/imgproc/imgproc.hpp>     // Procesamiento de imágenes
#include <opencv2/highgui/highgui.hpp>     // Interfaz gráfica

using namespace std;
using namespace cv;

int main(int argc, char *argv[])
{
//Cargo imagen
    Mat imagen = imread("pista_NANKAMAI_TSUINK__IRAR_CRISTIAN.png",IMREAD_UNCHANGED);
    if(imagen.empty()){
        cout << "Error: no se pudo abrir la imagen." << endl;
        return -1;
    }
//Creacion de ventanas
    namedWindow("Original", WINDOW_AUTOSIZE);
    namedWindow("Gris", WINDOW_AUTOSIZE);
    namedWindow("Ecualizada", WINDOW_AUTOSIZE);
    namedWindow("Mediana", WINDOW_AUTOSIZE);
    namedWindow("Resultado", WINDOW_AUTOSIZE);

    Mat gris;
    Mat ecualizada;
    Mat mediana;
    Mat resultado;
//Conversion a escala de grises
    if(imagen.channels() > 1){
        cvtColor(imagen, gris, COLOR_BGR2GRAY);
    }
    else{
        gris = imagen.clone();
    }
//Ecualizacion de histograma
    equalizeHist(gris, ecualizada);
//Filtro mediana
    medianBlur(ecualizada, mediana, 5);
//Binarizacion por umbral
    int T = 129;
    threshold(mediana, resultado, T, 255, THRESH_BINARY);
//Mostrar 
    imshow("Original", imagen);
    imshow("Gris", gris);
    imshow("Ecualizada", ecualizada);
    imshow("Mediana", mediana);
    imshow("Resultado", resultado);
//resultado
    imwrite("CodigoSecreto.png", resultado);
    waitKey(0);
    destroyAllWindows();
    return 0;
}