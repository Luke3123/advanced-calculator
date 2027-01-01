# Calculadora

[English](README.md)

Calculadora de terminal em C++. Você digita a expressão inteira e ela respeita a precedência e os parênteses.

```
> (2 + 3) * 4
= 20
> ans / 8
= 2,5
> 1 / 0
Erro: divisão por zero
```

Tem `+ - * / % ^`, histórico, o último resultado em `ans` e funciona em português e inglês (digite `lang`).

## Como rodar

Precisa do CMake e de um compilador C++ (no Windows, o Visual Studio com C++).

```
git clone https://github.com/lukasscruzz/advanced-calculator.git
cd advanced-calculator
cmake -B build
cmake --build build --config Release
```

Windows: `.\build\Release\calculator.exe`
Linux: `./build/calculator`

Testado só no Windows.

## Testes

```
ctest --test-dir build -C Release --output-on-failure
```

## Como funciona

O `calculator.cpp` lê a expressão com uma função para cada nível de precedência. O `main.cpp` é a parte do terminal e o `lang.h` tem os textos nos dois idiomas.

Ainda não tem funções como `sqrt` ou `sin`.

Lucas Freitas da Cruz
