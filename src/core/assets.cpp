#include "assets.hpp"

/* Funções auxiliares */
float widthFromHeight(Texture2D tex, float height){
    return height * (float)tex.width / (float)tex.height;
}

float heightFromWidth(Texture2D tex, float width){
    return width * (float)tex.height / (float)tex.width;
}

void drawTexture(Texture2D tex, Rectangle dest, bool centered){
    if (centered){
        DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, {tex.width / 2.0f, tex.height / 2.0f}, 0.0f, WHITE);
    }
    else{
        DrawTexturePro(tex, {0.0f, 0.0f, (float)tex.width, (float)tex.height}, dest, {0.0f, 0.0f}, 0.0f, WHITE);
    }
}

void drawButtons(const Button* buttons, const ButtonTextures* texs, const int* texOf, int count){
    // Basicamente essa função precisa receber um vetor que transforma um indice Id em um indice Tex, ambos geralmente vindo do mesmo namespace
    // Isso é feito para que Ids diferentes possam ter a mesma textura e ambos os vetores possam ter tamanhos diferentes 
    // Tambem é feito para poder dar nomes diferentes para cada botao/textura
    for (int i {0} ; i < count ; ++i){
        const ButtonTextures& t = texs[texOf[i]];
        drawTexture(buttons[i].hovered ? t.hovered : t.normal, buttons[i].bounds, false);
    }
}