#include <iostream>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

/*
    Estrutura que representa um aluno.
*/
struct Aluno
{
    int matricula;
    string nome;
    string curso;
    float nota1;
    float nota2;
    float media;
};

/*
    Estrutura de um nó da AVL.
*/
struct NoAVL
{
    Aluno aluno;
    NoAVL* esquerda;
    NoAVL* direita;
    int altura;
};

/*
    Classe responsável pela Árvore AVL.
*/
class ArvoreAVL
{
private:

    NoAVL* raiz;

    int altura(NoAVL* no)
    {
        return (no == nullptr) ? 0 : no->altura;
    }

    int maximo(int a, int b)
    {
        return (a > b) ? a : b;
    }

    int fatorBalanceamento(NoAVL* no)
    {
        if (no == nullptr)
            return 0;

        return altura(no->esquerda) - altura(no->direita);
    }

    NoAVL* criarNo(Aluno aluno)
    {
        NoAVL* novo = new NoAVL;

        novo->aluno = aluno;
        novo->esquerda = nullptr;
        novo->direita = nullptr;
        novo->altura = 1;

        return novo;
    }

    /*
        Rotação simples à direita.
    */
    NoAVL* rotacaoDireita(NoAVL* y)
    {
        NoAVL* x = y->esquerda;
        NoAVL* T2 = x->direita;

        x->direita = y;
        y->esquerda = T2;

        y->altura = 1 + maximo(
            altura(y->esquerda),
            altura(y->direita));

        x->altura = 1 + maximo(
            altura(x->esquerda),
            altura(x->direita));

        return x;
    }

    /*
        Rotação simples à esquerda.
    */
    NoAVL* rotacaoEsquerda(NoAVL* x)
    {
        NoAVL* y = x->direita;
        NoAVL* T2 = y->esquerda;

        y->esquerda = x;
        x->direita = T2;

        x->altura = 1 + maximo(
            altura(x->esquerda),
            altura(x->direita));

        y->altura = 1 + maximo(
            altura(y->esquerda),
            altura(y->direita));

        return y;
    }

    /*
        Inserção AVL.
    */
    NoAVL* inserir(NoAVL* no, Aluno aluno)
    {
        if (no == nullptr)
            return criarNo(aluno);

        if (aluno.matricula < no->aluno.matricula)
        {
            no->esquerda = inserir(no->esquerda, aluno);
        }
        else if (aluno.matricula > no->aluno.matricula)
        {
            no->direita = inserir(no->direita, aluno);
        }
        else
        {
            return no;
        }

        no->altura = 1 + maximo(
            altura(no->esquerda),
            altura(no->direita));

        int fb = fatorBalanceamento(no);

        // Caso LL
        if (fb > 1 &&
            aluno.matricula < no->esquerda->aluno.matricula)
        {
            return rotacaoDireita(no);
        }

        // Caso RR
        if (fb < -1 &&
            aluno.matricula > no->direita->aluno.matricula)
        {
            return rotacaoEsquerda(no);
        }

        // Caso LR
        if (fb > 1 &&
            aluno.matricula > no->esquerda->aluno.matricula)
        {
            no->esquerda = rotacaoEsquerda(no->esquerda);
            return rotacaoDireita(no);
        }

        // Caso RL
        if (fb < -1 &&
            aluno.matricula < no->direita->aluno.matricula)
        {
            no->direita = rotacaoDireita(no->direita);
            return rotacaoEsquerda(no);
        }

        return no;
    }

    /*
        Busca recursiva.
    */
    NoAVL* buscar(NoAVL* no, int matricula)
    {
        if (no == nullptr)
            return nullptr;

        if (matricula == no->aluno.matricula)
            return no;

        if (matricula < no->aluno.matricula)
            return buscar(no->esquerda, matricula);

        return buscar(no->direita, matricula);
    }

    /*
        Percurso em ordem.
    */
    void emOrdem(NoAVL* no)
    {
        if (no == nullptr)
            return;

        emOrdem(no->esquerda);

        cout << "\n--------------------------";
        cout << "\nMatricula: " << no->aluno.matricula;
        cout << "\nNome: " << no->aluno.nome;
        cout << "\nCurso: " << no->aluno.curso;
        cout << "\nNota 1: " << no->aluno.nota1;
        cout << "\nNota 2: " << no->aluno.nota2;
        cout << "\nMedia: " << no->aluno.media;
        cout << "\n--------------------------\n";

        emOrdem(no->direita);
    }

    float somaMedias(NoAVL* no)
    {
        if (no == nullptr)
            return 0;

        return no->aluno.media
            + somaMedias(no->esquerda)
            + somaMedias(no->direita);
    }

    int contarAlunos(NoAVL* no)
    {
        if (no == nullptr)
            return 0;

        return 1
            + contarAlunos(no->esquerda)
            + contarAlunos(no->direita);
    }

public:

    ArvoreAVL()
    {
        raiz = nullptr;
    }

    bool matriculaExiste(int matricula)
    {
        return buscar(raiz, matricula) != nullptr;
    }

    void inserirAluno(Aluno aluno)
    {
        raiz = inserir(raiz, aluno);
    }

    void buscarAluno(int matricula)
    {
        NoAVL* resultado = buscar(raiz, matricula);

        if (resultado == nullptr)
        {
            cout << "\nAluno nao encontrado.\n";
            return;
        }

        cout << "\n===== ALUNO ENCONTRADO =====\n";
        cout << "Matricula: " << resultado->aluno.matricula << endl;
        cout << "Nome: " << resultado->aluno.nome << endl;
        cout << "Curso: " << resultado->aluno.curso << endl;
        cout << "Nota 1: " << resultado->aluno.nota1 << endl;
        cout << "Nota 2: " << resultado->aluno.nota2 << endl;
        cout << "Media: " << resultado->aluno.media << endl;
    }

    void listarAlunos()
    {
        emOrdem(raiz);
    }

    void exibirMediaGeral()
    {
        int total = contarAlunos(raiz);

        if (total == 0)
        {
            cout << "\nNenhum aluno cadastrado.\n";
            return;
        }

        float mediaGeral = somaMedias(raiz) / total;

        cout << "\nMedia geral da turma: "
             << mediaGeral << endl;
    }
};

int main()
{
    ArvoreAVL arvore;
    int opcao;

    do
    {
        cout << "\n========== MENU ==========\n";
        cout << "1 - Inserir aluno\n";
        cout << "2 - Buscar aluno\n";
        cout << "3 - Listar alunos\n";
        cout << "4 - Exibir media geral\n";
        cout << "5 - Sair\n";
        cout << "Opcao: ";
        cin >> opcao;

        switch (opcao)
        {
        case 1:
        {
            Aluno aluno;

            cout << "\nMatricula: ";
            cin >> aluno.matricula;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Nome: ";
            getline(cin, aluno.nome);

            cout << "Curso: ";
            getline(cin, aluno.curso);

            cout << "Nota 1: ";
            cin >> aluno.nota1;

            while (aluno.nota1 < 0 || aluno.nota1 > 10)
            {
                cout << "Nota invalida! Digite novamente: ";
                cin >> aluno.nota1;
            }

            cout << "Nota 2: ";
            cin >> aluno.nota2;

            while (aluno.nota2 < 0 || aluno.nota2 > 10)
            {
                cout << "Nota invalida! Digite novamente: ";
                cin >> aluno.nota2;
            }

            aluno.media =
                (aluno.nota1 + aluno.nota2) / 2.0f;

            if (arvore.matriculaExiste(aluno.matricula))
            {
                cout << "\nMatricula ja cadastrada!\n";
            }
            else
            {
                arvore.inserirAluno(aluno);
                cout << "\nAluno inserido com sucesso!\n";
            }

            break;
        }

        case 2:
        {
            int matricula;

            cout << "\nDigite a matricula: ";
            cin >> matricula;

            arvore.buscarAluno(matricula);
            break;
        }

        case 3:
        {
            arvore.listarAlunos();
            break;
        }

        case 4:
        {
            arvore.exibirMediaGeral();
            break;
        }

        case 5:
        {
            cout << "\nEncerrando sistema...\n";
            break;
        }

        default:
        {
            cout << "\nOpcao invalida!\n";
        }
        }

    } while (opcao != 5);

    return 0;
}