#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <ctype.h> //caracter maisuculas para minusculas e vice versa

#define VERMELHO   "\x1b[31m"
#define VERMELHO   "\x1b[31m"
#define VERDE      "\x1b[32m"
#define LARANJA    "\x1b[33m"
#define AZUL       "\x1b[34m"
#define ROXO       "\x1b[35m"
#define CIANO      "\x1b[36m"
#define CINZA      "\x1b[37m"
#define MARROM     "\x1b[38;5;94m"
#define ROSA       "\x1b[38;5;213m"
#define RESET      "\x1b[0m"

char campo[2][6][6] = {
    {
        {' ', 'A', 'B', 'C', 'D', 'E'}, 
        {'1', '*', '*', '*', '*', '*'}, 
        {'2', '*', '*', '*', '*', '*'},
        {'3', '*', '*', '*', '*', '*'},
        {'4', '*', '*', '*', '*', '*'},
        {'5', '*', '*', '*', '*', '*'}
    },
    {
        {' ', 'A', 'B', 'C', 'D', 'E'}, 
        {'1', '*', '*', '*', '*', '*'}, 
        {'2', '*', '*', '*', '*', '*'},
        {'3', '*', '*', '*', '*', '*'},
        {'4', '*', '*', '*', '*', '*'},
        {'5', '*', '*', '*', '*', '*'}
    }
};

void minas();
int tabuleiro();
void jogada();
int bandeira(int, int, char);

int main()
{
   
    minas();

    tabuleiro();

    jogada();
    
}

void minas()
{
    srand(time(NULL));
   
    for(int i=0; i<5 ; i++)  //realiza o comando 5 vezes 
    {
       
        int x =1 + rand() % 5; // gera 2 numeros aleatorios para definir onde a mina sera colocada
        int y =1 + rand() % 5;
        if(campo[0][x][y] != 'M') //garente que nao coloque uma mina onde ja haja uma
        {
            campo[0][x][y]='M';
        }
        else 
        i--;
    }
}

int tabuleiro()
{
     for (int i = 0; i < 6; i++) { //printa o campo 
        for (int j = 0; j < 6; j++)
        {
            if(i==0 || j==0)
            {
                printf("\033[32m%c\033[0m ", campo[1][i][j]);
            }
            else
            switch (campo[1][i][j])
            {
                case 'F': printf(LARANJA"F " RESET); break;
                case 'M': printf(RESET"* "); break;
                case '1': printf(AZUL "1 " RESET); break;
                case '2': printf(VERDE "2 " RESET); break;
                case '3': printf(VERMELHO "3 " RESET); break;
                case '4': printf(ROXO "4 " RESET); break;
                case '5': printf(MARROM "5 " RESET); break;
                case '6': printf(CIANO "6 " RESET); break;
                case '7': printf(CINZA "7 " RESET); break;
                case '8': printf(ROSA "8 " RESET); break;
                default:  printf("%c ", campo[1][i][j]);
            }
            if(campo[1][i][j]!='*')
            {
             //   vitoria++;
            }
            //return vitoria;
        }
        printf("\n");
    }
}

void jogada()
{
    int l,c;
    char letra,f;

    do
    {    
        printf("\nDeseja colocar uma bandeira? [S]Sim [N]Nao: ");
        scanf(" %c", &f);
        f= tolower(f);
        printf("\n----------------------------------------\n");
        printf("Selecione a posicao que deseja jogar\n");
        printf("Linha: ");
        scanf("%d", &l);
        printf("Coluna: ");   
        scanf(" %c", &letra);
        letra = tolower(letra); // garante que nao sera escrito letras maisculas (codfido ASCCI muda para letras maisuclas)
        c = letra -96; //transforma letra em um numero inteiro, (Valor ASCCI de A e 97, entao A-96 = 1);
        
        bandeira(l, c, f);
        
        tabuleiro();

    } while (campo[0][l][c] != 'M' || f=='s'); //caso selecionou um espaco com mina perde

    printf("\n---------------VOCE PERDEU :(-----------------\n");

    for (int i = 0; i < 6; i++) //printa o campo com minas
    { 
        for (int j = 0; j < 6; j++)
        {
            if(i==0 || j==0)
            {
                printf("\033[32m%c\033[0m ", campo[0][i][j]);
            }
            else
            switch (campo[0][i][j])
            {
                case '1': printf(AZUL "1 " RESET); break;
                case '2': printf(VERDE "2 " RESET); break;
                case '3': printf(VERMELHO "3 " RESET); break;
                case '4': printf(ROXO "4 " RESET); break;
                case '5': printf(MARROM "5 " RESET); break;
                case '6': printf(CIANO "6 " RESET); break;
                case '7': printf(CINZA "7 " RESET); break;
                case '8': printf(ROSA "8 " RESET); break;
                default:  printf("%c ", campo[0][i][j]);
            }
        }
        printf("\n");
    }
}
int bandeira(int l, int c, char f)
{

    int contador = 0;
   

    switch(f)
    { 
    case 'n':
    for (int i = l-1; i <= l+1; i++)
    { 
        for (int j = c-1; j <= c+1; j++)
        {
                if(campo[0][i][j] == 'M')
                {
                    contador++;
                }
        }
    }
    switch (contador)
    {
        case 1: campo[1][l][c] = '1'; break;
        case 2: campo[1][l][c] = '2'; break;
        case 3: campo[1][l][c] = '3'; break;
        case 4: campo[1][l][c] = '4'; break;
        case 5: campo[1][l][c] = '5'; break;
        case 6: campo[1][l][c] = '6'; break;
        case 7: campo[1][l][c] = '7'; break;
        case 8: campo[1][l][c] = '8'; break;
        default: campo[1][l][c] = '0'; break;
    }
    break;
    case 's': campo[1][l][c] = 'F'; break;
    }
    return contador;
}