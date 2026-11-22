# InfBurgers
## Avisos
Tentar abrir o jogo sem um arquivo para pedidos e outro arquivo para histórico (nessa ordem) faz o jogo fechar imediatamente.
Os assets estão na pasta "assets" e devem sempre estar no mesmo diretório que o executável.

### Requisitos
C++17 e Raylib 5.0

### CMake
O CMake é muito útil para compilar o jogo, pois além de ter muitos arquivos fonte os includes dentro das pastas são todos gerenciados por ele.
(O CMake permite dar include em .hpp sem necessitar incluir o caminho relativo).
Para usar ele no vscode é preciso instalar a extensão CMake Tools. Com isso ele deve ler o CMakeLists.txt e se configurar.
Será gerado o executável dentro da pasta build. Se quiser testar o executável nesta pasta, será necessário colocar a pasta "assets" dentro do build também.
(Nunca esquecer de mandar os argumentos para argv).

### Terminal
Se quiser compilar pelo terminal, o seguinte comando funcionou no Windows:
g++ -std=c++17 -Wall -Iinclude/core -Iinclude/structures -Iinclude/states -IC:/raylib/include src/main.cpp src/core/*.cpp src/states/*.cpp src/structures/*.cpp -o TrabalhoFinalED.exe -LC:/raylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm
A pasta raylib se chamava "raylib" e ficava no C:/ diretamente.

### Pastas
Todos os headers estão na pasta include e todos os códigos fonte estão em src.
"core" possui os códigos mais gerais que são utilizados em vários pontos.
"states" possui os códigos de cada estado do jogo (em jogo, menus, etc).
"structures" possui os códigos de todas as estruturas de dados implementadas.
