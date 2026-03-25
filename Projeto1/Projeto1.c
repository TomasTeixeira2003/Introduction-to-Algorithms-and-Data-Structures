/*
Ficheiro: Projeto.c
Autor: Tomas Sobral Teixeira
Numero: 103796
Descricao: Este programa consiste num sistema de gestao de voos entre aeroportos.
    A interacao com o programa ocorre atraves de um conjunto de linhas compostas por
    uma letra (comando) e um numero de argumentos dependente do comando a executar.
    Os comandos que o programa recebe sao os seguintes:
        q: termina o programa;
        a: adiciona um novo aeroporto ao sistema;
        l: lista os aeroportos;
        v: adiciona um voo ou lista todos os voos;
        p: lista os vos com partida de um aeroporto;
        c: lista os voos com chegada a um aeroporto;
        t: avanca a data do sistema.
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ID 4 /*Tamanho de um identificador de aeroporto*/
#define PAIS 31 /*Tamanho maximo da string "pais"*/
#define CIDADE 51 /*Tamanho maximo da string "cidade"*/
#define AEROPORTO 40 /*Numero maximo de aeroportos*/
#define VOOS 30000 /*Numero maximo de voos que podem existir*/
#define SZ_VOO 7 /*Tamanho maximo de um codigo de voo*/
#define MIN_PASSAGEIROS 10 /*Menor numero maximo de passageiros num voo*/
#define MAX_PASSAGEIROS 100 /*Maior numero maximo de passageiros num voo*/
#define DURACAO 12 /*Duracao maxima de um voo*/
#define TRUE 1 /*Booleano verdadeiro*/
#define FALSE 0 /*Booleano para falso*/
#define MAX_HORAS 24/*Numero maximo de horas num dia*/
#define MAX_MINUTOS 60/*Numero maximo de minutos numa hora*/



/*Estrutura de dados que define uma hora*/
typedef struct Hora
{
    int horas; /*Horas de uma hora*/
    int minutos; /*Minutos de uma hora*/
} Hora;



/*Estrutura de dados que define uma data*/
typedef struct Data
{
    int dia; /*Dia de uma data*/
    int mes; /*Mes de uma data*/
    int ano; /*Ano de uma data*/
} Data;



/*Estrutura de dados que define um aeroporto*/
typedef struct Aeroporto
{
    char id[ID]; /*Identificador de um aeroporto (3 letras maiusculas)*/
    char pais[PAIS]; /*Identificador de um pais*/
    char cidade[CIDADE]; /*Identificador de uma cidade*/
} Aeroporto;



/*Estrutura de dados que define um voo*/
typedef struct Voo
{
    char codigo[SZ_VOO]; /*Codigo de um voo(2 letras maiusculas + numero entre 1-9999)*/
    char aero_partida[ID]; /*ID do aeroporto de partida*/
    char aero_chegada[ID]; /*ID do aeroporto de chegada*/
    Data data_partida; /*Data de partida do voo*/
    Hora hora_partida; /*Hora de partida do voo*/
    Hora duracao; /*Duracao do voo*/
    int passageiros; /*Numero maximo de passageiros*/
} Voo;




/* Variaveis Globais */

int global_num_voos = 0; /*Numero de voos no vetor de voos*/
Voo global_vec_voos[VOOS]; /*Vetor com todos os voos*/

int global_num_aero = 0; /*Numero de aeroportos no vetor de aeroportos*/
Aeroporto global_vec_aeroportos[AEROPORTO]; /*Vetor com todos os aeroportos*/

Data global_data = {1, 1, 2022}; /*Data atual do sistema*/





/*Esta funcao verifica se o ID recebido como argumento representa um aeroporto
ja existente no vetor de aeroportos*/
int check_aeroporto(char id[ID])
{
    int i;

    for(i = 0; i < global_num_aero; i++)
    {
        if(!strcmp(global_vec_aeroportos[i].id, id))
        {
            return TRUE;
        }
    }
    return FALSE;
}



/*Esta funcao escreve no stdout "airport <IDAeroporto>" onde 
<IDAeroporto> é o ID do aeroporto criado.*/
int comando_A()
{
    Aeroporto aeroporto; /*Aeroporto a ser testado*/
    int i;

    /*Le a 1a palavra como ID, a 2a como o pais e o resto da linha como a cidade*/
    scanf("%s %s %[^\n]", aeroporto.id, aeroporto.pais, aeroporto.cidade);  

    /*Verifica se o ID do aeroporto eh uma string de maiusculas*/
    for(i = 0; i < ID - 1; i++)
    {
        if(aeroporto.id[i] < 'A' || aeroporto.id[i] > 'Z')
        {
            printf("invalid airport ID\n");
            return 0;
        }
    }

    /*Verifica se o aeroporto, se criado, excede o limite maximo de aeroportos*/
    if(global_num_aero == AEROPORTO)
    {
        printf("too many airports\n");
        return 0;
    }

    /*Verifica se ja existe um aeroporto com o mesmo id*/
    if(check_aeroporto(aeroporto.id))
    {
        printf("duplicate airport\n");
        return 0;
    }   
    
    global_vec_aeroportos[global_num_aero] = aeroporto; /*Adiciona o aeroporto ao vetor de aeroportos*/
    printf("airport %s\n", aeroporto.id);
    global_num_aero++; /*Aumenta o numero de aeroportos no vetor*/
    return  0; 
}



/*Esta funcao devolve o numero de voos com origem no aeroporto com o identificador ID*/
int num_voos_aeroporto(char id[ID])
{
    int i = 0;
    int num_voos_aero = 0; /*Numero de voos com origem no aeroporto com o identificador ID*/

    while (i < global_num_voos)
    {
        if(!strcmp(global_vec_voos[i].aero_partida, id))
        {
            num_voos_aero++;
        }
        i++;
    }
    return num_voos_aero;
}



/*Esta funcao ordena os IDs dos aeroportos do 
vetor de aeroportos por ordem alfabetica*/
void bubble_sort_aero()
{
    Aeroporto temp; /*Aeroporto que guarda uma copia dos IDs a trocar*/
    int i, j;
    int done; /*Condicao de paragem caso o vetor ja esteja ordenado*/
    
    for(i = 1; i < global_num_aero; i++)
    {
        done = 1;
        for(j = 0; j < global_num_aero - i; j++)
        {
            /*strcmp devolve um valor maior que 0 se a primeira letra da str1 
            nao igual em str2 for maior do que esta em ASCII*/
            if(strcmp(global_vec_aeroportos[j].id, 
                global_vec_aeroportos[j + 1].id) > 0)
            {
                temp = global_vec_aeroportos[j];
                global_vec_aeroportos[j] = global_vec_aeroportos[j + 1];
                global_vec_aeroportos[j + 1] = temp;
                done = 0;
            }
        }
        if(done) break;
    }
}



/*Caso nao seja escrito nenhum ID*/
void comando_L_sem_IDs()
{
    int i = 0;

    bubble_sort_aero();
    while(i < global_num_aero)
    {
        printf("%s %s %s %d\n", global_vec_aeroportos[i].id, 
            global_vec_aeroportos[i].cidade, 
            global_vec_aeroportos[i].pais,
            num_voos_aeroporto(global_vec_aeroportos[i].id));
        i++;
    }
}



/*Esta funcao escreve no stdout "<IDAeroporto> <cidade> <pais> #voos" 
por cada ID de aeroporto escrito no stdin ou para todos os aeroportos, caso
nao seja escrito nenhum ID.*/
int comando_L()
{
    char c = ' '; /*Variavel responsavel por verificar quantos IDs ha*/
    char id[ID]; /*ID de um aeroporto lido no stdin*/
    int i;
    int existe;/*Variavel responsavel por verificar se existe um aeroporto com o ID lido*/

    if(getchar() == '\n')
    {
        comando_L_sem_IDs();
        return 0;
    }
    
    /*Este ciclo vai ler IDs do stdin ate ler '\n'*/
    while(c != '\n')
    {
        scanf("%s", id);
        
        for(i = 0; i < global_num_aero; i++)
        {
            existe = FALSE;
            /*Verificar se o ID lido corresponde a um aeroporto*/
            if(!strcmp(id, global_vec_aeroportos[i].id))
            {
                existe = TRUE;
                break;
            }
        }
        /*Se o ID lido corresponder a um aeroporto, aparecera no stdout
            <IDAeroporto> <cidade> <pais> #voos*/
        if(existe)
        {
            printf("%s %s %s %d\n", id, global_vec_aeroportos[i].cidade, 
                global_vec_aeroportos[i].pais, 
                num_voos_aeroporto(id));
        }
        /*Se o ID lido nao existir, aparecera no stdout a mensagem de erro*/
        else
        {
            printf("%s: no such airport ID\n", id);
        }
        c = getchar();
    }
    return 0;  
}



/*Esta funcao compara duas datas recebidas como argumentos e devolve TRUE se a 
primeira for posterior, FALSE se for anterior e -TRUE se as datas forem iguais*/
int compara_datas(Data data1, Data data2)
{
    if (data1.ano < data2.ano)
        return FALSE;

    else if (data1.ano > data2.ano)
        return TRUE;

    if (data1.ano == data2.ano)
    {
        if (data1.mes < data2.mes)
            return FALSE;
        else if (data1.mes > data2.mes)
            return TRUE;
        else if (data1.dia < data2.dia)
            return FALSE;
        else if(data1.dia > data2.dia)
            return TRUE;
        else
            return -TRUE;
    }
    return -TRUE;
}



/*Esta funcao verifica se a data2 ocorre mais de um ano no futuro em relacao a data1*/
int mais_de_ano(Data data1, Data data2)
{
     if (data1.ano < data2.ano && data1.mes <= data2.mes && data1.dia < data2.dia)
        return TRUE;
    else
    {
        return FALSE;
    }
}



/*Esta funcao valida o codigo de um voo*/
int valida_codigo_voo(Voo voo)
{
    int i;
    int len;

    /*Verifica se o codigo comeca com 2 maiusculas e um numero dferente de 0*/
    if((voo.codigo[0] < 'A' || voo.codigo[0] > 'Z') || (voo.codigo[1] < 'A' 
        || voo.codigo[1] > 'Z') || voo.codigo[2] == '0')
    {
        return FALSE;
    }
    len = strlen(voo.codigo);
    /*Verifica se depois das letras esta um numero entre 1 e 9999*/
    for(i = 2; i < len; i++)
    {
        if(!(voo.codigo[i] >= '0' && voo.codigo[i] <= '9'))
        {
            return FALSE;
        }
    }
    return TRUE;
}



/*Esta funcao verifica se o voo ja existe no vetor de voos*/
int voo_ja_existe(Voo voo)
{
    int i;

    /*Verifica se ja existe um voo com o mesmo codigo no mesmo dia*/
    for(i = 0; i < global_num_voos; i++)
    {
        if(!strcmp(global_vec_voos[i].codigo, voo.codigo) && 
            compara_datas(global_vec_voos[i].data_partida, voo.data_partida) 
            == -TRUE)
        {
            return TRUE;
        }
    }
    return FALSE;
}



/*Caso nao seja escrito nenhum voo*/
void comando_V_sem_IDs()
{
    int i = 0;
    while(i < global_num_voos)
    {
        printf("%s %s %s %02d-%02d-%d %02d:%02d\n", 
            global_vec_voos[i].codigo, 
            global_vec_voos[i].aero_partida, 
            global_vec_voos[i].aero_chegada, 
            global_vec_voos[i].data_partida.dia, 
            global_vec_voos[i].data_partida.mes, 
            global_vec_voos[i].data_partida.ano, 
            global_vec_voos[i].hora_partida.horas, 
            global_vec_voos[i].hora_partida.minutos);
        i++;
    }
}



/*Esta funcao adiciona um voo ao vetor de 
voos ou escreve todos os voos no stdin.*/
int comando_V()
{
    Voo voo; /*Voo a ser testado*/

    if(getchar() == '\n')
    {
        comando_V_sem_IDs();
        return 0;
    }

    scanf("%s %s %s %d-%d-%d %d:%d %d:%d %d", voo.codigo, voo.aero_partida, 
        voo.aero_chegada, &voo.data_partida.dia, &voo.data_partida.mes, 
        &voo.data_partida.ano, &voo.hora_partida.horas, &voo.hora_partida.minutos, 
        &voo.duracao.horas, &voo.duracao.minutos, &voo.passageiros);

    if(valida_codigo_voo(voo) == FALSE)
    {
        printf("invalid flight code\n");
        return 0;
    }

    if(voo_ja_existe(voo) == TRUE)
    {
        printf("flight already exists\n");
        return 0;
    }

    /*Verifica se o aeroporto de partida existe no vetor de aeroportos*/
    if(check_aeroporto(voo.aero_partida) == FALSE)
    {
        printf("%s: no such airport ID\n", voo.aero_partida);
        return 0;
    }

    /*Verifica se o aeroporto de partida existe no vetor de aeroportos*/
    if(check_aeroporto(voo.aero_chegada) == FALSE)
    {
        printf("%s: no such airport ID\n", voo.aero_chegada);
        return 0;
    }

    /*Verifica se o novo voo, a ser criado, ultrapassa o limite de voos*/
    if(global_num_voos == VOOS)
    {
        printf("too many flights\n");
        return 0;
    }

    /*Verifica se a data do voo esta no passado ou mais de um ano no futuro*/
    if(compara_datas(global_data, voo.data_partida) == TRUE 
        || mais_de_ano(global_data, voo.data_partida))
    {
        printf("invalid date\n");
        return 0;
    }

    /*Verifica se a duracao do voo eh superior a 12 horas*/
    if((voo.duracao.horas > DURACAO) || (voo.duracao.horas == DURACAO 
        && voo.duracao.minutos > 0))
    {
        printf("invalid duration\n");
        return 0;
    }

    /*Verifica se a capacidade eh um numero entre 10 e 100*/
    if(voo.passageiros < MIN_PASSAGEIROS && voo.passageiros > MAX_PASSAGEIROS)
    {
        printf("invalid capacity\n");
        return 0;
    }
    global_vec_voos[global_num_voos] = voo;
    global_num_voos++;
    return 0;
}



/*Esta funcao compara duas horas recebidas como argumentos e devolve TRUE se a 
primeira for posterior, FALSE se for anterior e -TRUE se as horas forem iguais*/
int compara_horas(Hora hora1, Hora hora2)
{
    if(hora1.horas > hora2.horas)
    {
        return TRUE;
    }
    else if(hora1.horas == hora2.horas)
    {
        if(hora1.minutos > hora2.minutos)
        {
            return TRUE;
        }
        else if(hora1.minutos < hora2.minutos)
        {
            return FALSE;
        }
        else
        {
            return -TRUE;
        }
    }
    return FALSE;
}



/*Esta funcao ordena os voos com origem num 
determinado aeroporto por ordem cronologica*/
void bubble_sort_partidas(Voo voos_aero_p[], int pos)
{
    Voo temp; /*Voo que guarda uma copia dos voos a trocar*/
    int i, j;
    int done; /*Condicao de paragem caso o vetor ja esteja ordenado*/

    for(i = 1; i < pos; i++)
    {
        done = 1;
        for(j = 0; j < pos - i; j++)
        {
            if(compara_datas(voos_aero_p[j].data_partida, 
                voos_aero_p[j + 1].data_partida) == TRUE)
            {
                temp = voos_aero_p[j];
                voos_aero_p[j] = voos_aero_p[j + 1];
                voos_aero_p[j + 1] = temp;
                done = 0;
            }
            else if(compara_datas(voos_aero_p[j].data_partida, 
                voos_aero_p[j + 1].data_partida) == -TRUE)
            {
                if(compara_horas(voos_aero_p[j].hora_partida, 
                    voos_aero_p[j + 1].hora_partida) == TRUE)
                {
                    temp = voos_aero_p[j];
                    voos_aero_p[j] = voos_aero_p[j + 1];
                    voos_aero_p[j + 1] = temp;
                    done = 0;
                }
            }
        }
        if(done) break;
    }
}



/*Esta funcao escreve no stdout <códigoVoo> <IDAeroportoChegada> <dataPartida> 
<horaPartida> por cada voo cujo aeroporto de partida seja o que tem o ID
lido no stdin, um por linha ordenados por data e hora de partida*/
int comando_P()
{
    Voo voos_aero_p[VOOS]; /*Vetor de voos com origem no aeroporto com o ID recebido*/
    int i;
    int pos = 0; /*Comprimento do vetor voos_aero_p*/
    char id[ID]; /*ID do aeroporto de partida*/

    scanf("%s", id);
    if(!check_aeroporto(id))
    {
        printf("%s: no such airport ID\n", id);
        return 0;
    }

    /*Copiar os voos que partem do aeroporto id para o vetor voos_aero_p*/
    for(i = 0; i < global_num_voos; i++)
    {
        if(!strcmp(global_vec_voos[i].aero_partida, id))
        {
            voos_aero_p[pos] = global_vec_voos[i];
            pos++;
        }
    }

    bubble_sort_partidas(voos_aero_p, pos);

    /*Escrever os voos do vetor voos_aero_p no stdin*/
    for(i = 0; i < pos; i++)
    {
        printf("%s %s %02d-%02d-%d %02d:%02d\n", voos_aero_p[i].codigo, 
            voos_aero_p[i].aero_chegada, voos_aero_p[i].data_partida.dia,
            voos_aero_p[i].data_partida.mes, voos_aero_p[i].data_partida.ano,
            voos_aero_p[i].hora_partida.horas, 
            voos_aero_p[i].hora_partida.minutos);
    }
    return 0;
}



/*Esta funcao calcula a data de chegada dos voos*/
void mudanca_datas(Voo voos_aero_c[], int pos)
{
    int i;
    enum meses {JAN=1, FEV, MAR, ABR, MAI, JUN, JUL, AGO, SET, OUT, NOV, DEZ };
    for(i = 0; i < pos; i++)
    {
        /*Verifica se o aumento do dia causa mudanca do mes*/
        if((voos_aero_c[i].data_partida.mes == JAN || 
            voos_aero_c[i].data_partida.mes == MAR ||
            voos_aero_c[i].data_partida.mes == MAI || 
            voos_aero_c[i].data_partida.mes == JUL ||
            voos_aero_c[i].data_partida.mes == AGO || 
            voos_aero_c[i].data_partida.mes == OUT ||
            voos_aero_c[i].data_partida.mes == DEZ) 
            && voos_aero_c[i].data_partida.dia > 31)
        {
            voos_aero_c[i].data_partida.dia = 1;
            voos_aero_c[i].data_partida.mes++;
        }
        else if((voos_aero_c[i].data_partida.mes == ABR || 
            voos_aero_c[i].data_partida.mes == JUN || 
            voos_aero_c[i].data_partida.mes == SET || 
            voos_aero_c[i].data_partida.mes == NOV) 
            && voos_aero_c[i].data_partida.dia > 30)
        {
            voos_aero_c[i].data_partida.dia = 1;
            voos_aero_c[i].data_partida.mes++;
        }
        else if(voos_aero_c[i].data_partida.mes == FEV 
            && voos_aero_c[i].data_partida.dia > 28)
        {
            voos_aero_c[i].data_partida.dia = 1;
            voos_aero_c[i].data_partida.mes++;
        }

        /*Verifica se o aumento do mes causa mudanca do ano*/
        if(voos_aero_c[i].data_partida.mes > 12)
        {
            voos_aero_c[i].data_partida.mes = 1;
            voos_aero_c[i].data_partida.ano++;
        }
    }
}



/*Esta funcao calcula a hora  de chegada dos voos*/
void hora_chegada(Voo voos_aero_c[], int pos) 
{
    int i;

    /*A hora de partida passa a ser hora de chegada e 
    a data de partida passa a ser data de chegada.*/
    for(i = 0; i < pos; i++)
    {
        if((voos_aero_c[i].hora_partida.minutos + voos_aero_c[i].duracao.minutos) 
            >= MAX_MINUTOS)
        {
            voos_aero_c[i].hora_partida.minutos += voos_aero_c[i].duracao.minutos 
                - MAX_MINUTOS;
            voos_aero_c[i].hora_partida.horas++;
        }
        else
        {
            voos_aero_c[i].hora_partida.minutos += voos_aero_c[i].duracao.minutos;
        }

        if((voos_aero_c[i].hora_partida.horas + voos_aero_c[i].duracao.horas) 
            >= MAX_HORAS)
        {
            voos_aero_c[i].hora_partida.horas += voos_aero_c[i].duracao.horas
                - MAX_HORAS;
            voos_aero_c[i].data_partida.dia++;
        }
        else
        {
            voos_aero_c[i].hora_partida.horas += voos_aero_c[i].duracao.horas;
        }
    }
}



/*Esta funcao ordena os voos com origem num 
determinado aeroporto por ordem cronologica*/
void bubble_sort_chegadas(Voo voos_aero_c[], int pos)
{
    Voo temp; /*Voo que guarda uma copia dos voos a trocar*/
    int i, j;
    int done; /*Condicao de paragem caso o vetor ja esteja ordenado*/

    for(i = 1; i < pos; i++)
    {
        done = 1;
        for(j = 0; j < pos - i; j++)
        {
            if(compara_datas(voos_aero_c[j].data_partida, 
                voos_aero_c[j + 1].data_partida) == TRUE)
            {
                temp = voos_aero_c[j];
                voos_aero_c[j] = voos_aero_c[j + 1];
                voos_aero_c[j + 1] = temp;
                done = 0;
            }
            else if(compara_datas(voos_aero_c[j].data_partida, 
                voos_aero_c[j + 1].data_partida) == -TRUE)
            {
                if(compara_horas(voos_aero_c[j].hora_partida, 
                    voos_aero_c[j + 1].hora_partida) == TRUE)
                {
                    temp = voos_aero_c[j];
                    voos_aero_c[j] = voos_aero_c[j + 1];
                    voos_aero_c[j + 1] = temp;
                    done = 0;
                }
            }
        }
        if(done) break;
    }
}



/*Esta funcao escreve no stdout <códigoVoo> <IDAeroportoPartida> <dataChegada> 
<horaChegada> por cada voo cujo aeroporto de chegada seja o que tem o ID
lido no stdin, um por linha ordenados por data e hora de chegada*/
int comando_C()
{
    Voo voos_aero_c[VOOS]; /*Vetor de voos com partida no aeroporto com o ID recebido*/
    int i;
    int pos = 0; /*Comprimento do vetor voos_aero_p*/
    char id[ID]; /*ID do aeroporto de chegada*/

    scanf("%s", id);
    if(!check_aeroporto(id))
    {
        printf("%s: no such airport ID\n", id);
        return 0;
    }

    /*Copiar os voos que partem do aeroporto id para o vetor voos_aero_c*/
    for(i = 0; i < global_num_voos; i++)
    {
        if(!strcmp(global_vec_voos[i].aero_chegada, id))
        {
            voos_aero_c[pos] = global_vec_voos[i];
            pos++;
        }
    }

    hora_chegada(voos_aero_c, pos);
    mudanca_datas(voos_aero_c, pos);
    bubble_sort_chegadas(voos_aero_c, pos);

    /*Escrever os voos do vetor voos_aero_c no stdin*/
    for(i = 0; i < pos; i++)
    {
        printf("%s %s %02d-%02d-%d %02d:%02d\n", voos_aero_c[i].codigo, 
            voos_aero_c[i].aero_partida, voos_aero_c[i].data_partida.dia,
            voos_aero_c[i].data_partida.mes, voos_aero_c[i].data_partida.ano,
            voos_aero_c[i].hora_partida.horas, 
            voos_aero_c[i].hora_partida.minutos);
    }
    return 0;
}



/*Esta funcao escreve no stdout "<data>" onde <data> eh o novo 
valor da data atual. Em caso de erro, escreve "invalid date"*/
void comando_T()
{
    Data nova_data;/*Nova data fornecida pelo utilizador*/

    scanf("%d-%d-%d", &nova_data.dia, &nova_data.mes, &nova_data.ano);

    /*Se a data for mais de um ano no futuro (if) ou for no passado (switch case)
    da erro. Senao, assume a data introduzida como a data do sistema*/
    if(!mais_de_ano(global_data, nova_data))
    {
        switch(compara_datas(nova_data, global_data))
        {
            case(TRUE):
            case(-TRUE):
                printf("%02d-%02d-%d\n", nova_data.dia, nova_data.mes, 
                    nova_data.ano);
                global_data = nova_data;
                break;
            
            case(FALSE):
                printf("invalid date\n");
                break;
        }
    }
    else
    {
        printf("invalid date\n");
    }
}



/*Funcao principal do programa que le o primeiro char inserido pelo 
utilizador no stdin e corre o comando correspondente*/
int main()
{
    char comando;/*Comando dado pelo utilizador no stdin*/

    while (TRUE)
    {
        comando = getchar(); /*Le o comando dado pelo utilizador no stdin*/
        switch(comando)
        {
            case('q'):
                return 0;
                break;

            case('a'):
                comando_A();
                break;
            
            case('l'):
                comando_L();
                break;
            
            case('v'):
                comando_V();
                break;

            case('p'):
                comando_P(); 
                break;

            case('c'):  
                comando_C();
                break;

            case('t'):
                comando_T();
                break;
        }
    }
}