#include <iostream>
using namespace std;

void heapify(int vetor[], int n, int i)
{
    int maior = i;

    int esquerda = 2 * i + 1;
    int direita = 2 * i + 2;

    if (esquerda < n &&
        vetor[esquerda] > vetor[maior])
    {
        maior = esquerda;
    }

    if (direita < n &&
        vetor[direita] > vetor[maior])
    {
        maior = direita;
    }

    if (maior != i)
    {
        swap(vetor[i], vetor[maior]);
        heapify(vetor, n, maior);
    }
}

void heapSort(int vetor[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(vetor, n, i);
    }

    for (int i = n - 1; i > 0; i--)
    {
        swap(vetor[0], vetor[i]);
        heapify(vetor, i, 0);
    }
}

int main()
{
    int vetor[] = {12, 5, 20, 3, 18, 7, 10};

    int n = sizeof(vetor) / sizeof(vetor[0]);

    cout << "Antes:\n";

    for (int i = 0; i < n; i++)
    {
        cout << vetor[i] << " ";
    }

    heapSort(vetor, n);

    cout << "\n\nDepois:\n";

    for (int i = 0; i < n; i++)
    {
        cout << vetor[i] << " ";
    }

    return 0;
}