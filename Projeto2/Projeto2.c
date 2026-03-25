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
        t: avanca a data do sistema;
        r: adiciona uma reserva ou elimina as reservas de um voo;
        e: elimina vooos ou reserva.
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<CONSTANTES>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/

#define ID 4 /*Tamanho de um identificador de aeroporto*/
#define PAIS 31 /*Tamanho maximo da string "pais"*/
#define CIDADE 51 /*Tamanho maximo da string "cidade"*/
#define AEROPORTO 40 /*Numero maximo de aeroportos*/
#define VOOS 30000 /*Numero maximo de voos que podem existir*/
#define SZ_VOO 7 /*Tamanho maximo de um codigo de voo*/
#define MIN_PASSAGEIROS 10 /*Menor numero maximo de passageiros num voo*/
#define DURACAO 12 /*Duracao maxima de um voo*/
#define TRUE 1 /*Booleano verdadeiro*/
#define FALSE 0 /*Booleano para falso*/
#define MAX_HORAS 24/*Numero maximo de horas num dia*/
#define MAX_MINUTOS 60/*Numero maximo de minutos numa hora*/
#define MAX_INPUT 65535 /*Tamanho maximo de uma instrucao*/

/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/
/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/



/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<ESTRUTURAS>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/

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



typedef struct Reserva
{
    char *codigo; /*Codigo de uma reserva*/
    int num_passageiros; /*Numero de passageiros de uma reserva*/
    char codigo_voo[SZ_VOO];/*Codigo do voo da reserva*/
    Data data_voo; /*Data do voo da reserva*/
    struct Reserva *next; /*Ponteiro para a proxima reserva de uma lista de reservas*/
} Reserva;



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
    Reserva *head; /*Ponteiro para o primeiro elemento da lista de reservas do voo*/
} Voo;


/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/
/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/



/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<VARIAIVEIS GLOBAIS>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/

int global_num_voos = 0; /*Numero de voos no vetor de voos*/
Voo global_vec_voos[VOOS]; /*Vetor com todos os voos*/

int global_num_aero = 0; /*Numero de aeroportos no vetor de aeroportos*/
Aeroporto global_vec_aeroportos[AEROPORTO]; /*Vetor com todos os aeroportos*/

Data global_data = {1, 1, 2022}; /*Data atual do sistema*/

/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/
/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/



/*Esta funcao verifica se um caracter eh uma letra maiuscula*/
int eh_maiuscula(char c)
{
    if(c < 'A' || c > 'Z')
    {
        return FALSE;
    }
    return TRUE;
}



/*Esta funcao verifica se um caracter eh um digito*/
int eh_digito(char c)
{
    if(c < '0' || c > '9')
    {
        return FALSE;
    }
    return TRUE;
}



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
        if(!eh_maiuscula(aeroporto.id[i]))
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
    int existe = FALSE;/*Variavel responsavel por verificar se existe um aeroporto com o ID lido*/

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
    if(!eh_maiuscula(voo.codigo[0]) || !eh_maiuscula(voo.codigo[1])
        || voo.codigo[2] == '0')
    {
        return FALSE;
    }
    len = strlen(voo.codigo);
    /*Verifica se depois das letras esta um numero entre 1 e 9999*/
    for(i = 2; i < len; i++)
    {
        if(!eh_digito(voo.codigo[i]))
        {
            return FALSE;
        }
    }
    return TRUE;
}



/*Esta funcao verifica se o voo ja existe no vetor de voos*/
int voo_ja_existe(char codigo_voo[], Data data_partida)
{
    int i;

    /*Verifica se ja existe um voo com o mesmo codigo no mesmo dia*/
    for(i = 0; i < global_num_voos; i++)
    {
        if(!strcmp(global_vec_voos[i].codigo, codigo_voo) && 
            compara_datas(global_vec_voos[i].data_partida, data_partida) 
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
voos ou escreve todos os voos no stdout.*/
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

    if(voo_ja_existe(voo.codigo, voo.data_partida) == TRUE)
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
    if(voo.passageiros < MIN_PASSAGEIROS)
    {
        printf("invalid capacity\n");
        return 0;
    }

    voo.head = NULL;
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
void bubble_sort_voos(Voo* voos_aero, int pos)
{
    Voo temp; /*Voo que guarda uma copia dos voos a trocar*/
    int i, j;
    int done; /*Condicao de paragem caso o vetor ja esteja ordenado*/

    for(i = 1; i < pos; i++)
    {
        done = 1;
        for(j = 0; j < pos - i; j++)
        {
            if(compara_datas((voos_aero + j)->data_partida, 
                (voos_aero + j + 1)->data_partida) == TRUE)
            {
                temp = *(voos_aero + j);
                *(voos_aero + j) = *(voos_aero + j + 1);
                *(voos_aero + j + 1) = temp;
                done = 0;
            }
            else if(compara_datas((voos_aero + j)->data_partida, 
                (voos_aero + j + 1)->data_partida) == -TRUE)
            {
                if(compara_horas((voos_aero + j)->hora_partida, 
                    (voos_aero + j + 1)->hora_partida) == TRUE)
                {
                    temp = *(voos_aero + j);
                    *(voos_aero + j) = *(voos_aero + j + 1);
                    *(voos_aero + j + 1) = temp;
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

    bubble_sort_voos(voos_aero_p, pos);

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
    bubble_sort_voos(voos_aero_c, pos);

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



/*<<<<<<<<<<<<<<<<<<<<<<<<<FUNCOES DE LIMPEZA DE MEMORIA>>>>>>>>>>>>>>>>>>>>>>*/

/*Esta funcao da free do codigo da reserva e da reserva em si*/
void free_reserva(Reserva *reserva)
{
    free(reserva->codigo);
    free(reserva);
}



/*Esta funcao elimina a primeira reserva de um voo*/
void elimina_primeira_reserva(Voo *voo)
{
    Reserva** head = &voo->head;
    Reserva *aux;

    aux = *head;
    *head = (*head)->next;
    free_reserva(aux);
}



/*Esta funcao elimina todas as reservas de um voo*/
void elimina_reservas_voo(Voo *voo)
{
    while (voo->head != NULL) 
    {
        elimina_primeira_reserva(voo);
    }
    return;
}



/*Esta funcao da free de toda a memoria alocada 
dinamicamente ao longo da execucao do programa*/
void limpa_memoria()
{
    int i;
    for(i = 0; i < global_num_voos; i++)
    {
        elimina_reservas_voo(&global_vec_voos[i]);
    }
}



/*Esta funcao verifica se a memoria esgotou, 
limpando a memoria e terminando o programa*/
void check_memoria(void* pointer)
{
    if(pointer == NULL)
    {
        limpa_memoria();
        printf("No memory\n");
        exit(1);
    }
}

/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/
/*<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*/



/*Esta funcao valida o codigo de uma reserva*/
int valida_codigo_reserva(char codigo_reserva[])
{
    int i;
    int len = strlen(codigo_reserva); /*Comprimento do codigo da reserva*/

    if(len < 10)
    {
        return FALSE;
    }

    for(i = 0; i < len; i++)
    {
        if(!eh_digito(codigo_reserva[i]) && !eh_maiuscula(codigo_reserva[i]))
        {
            return FALSE;
        }
    }
    return TRUE;
}



/*Esta funcao verifica se a reserva excede a capacidade do voo*/
int check_num_reservas(int num_passageiros, int capacidade)
{
    if(capacidade - num_passageiros < 0)
    {
        return FALSE;
    }
    return TRUE;
}



/*Esta funcao le o uma string de tamanho indefinido do stdin */
char *le_codigo(char buffer[])
{
    char *codigo; /*Ponteiro para o codigo lido*/
    
    codigo = (char*) malloc(sizeof(char) * (strlen(buffer) + 1));
    check_memoria(codigo);

    strcpy(codigo, buffer);
    
    return codigo;
}



/*Esta funcao verifica se ja existe uma reserva com o codigo que recebe como argumento*/
Reserva* reserva_ja_existe(char *codigo_reserva)
{
    int i;
    Reserva *atual; /*Ponteiro para a reseva a ser testada*/

    for(i = 0; i < global_num_voos; i++)
    {
        atual = global_vec_voos[i].head;
        while (atual != NULL) 
        {
            if(!strcmp(atual->codigo, codigo_reserva))
            {
                return atual;
            }
            atual = atual->next;
        }
    }
    return NULL;
}



/*Esta funcao compara dois codigos de reservas e verifica qual 
deles vem depois do outro, por ordem lexicografica*/
int compara_reservas (Reserva *primeira , Reserva *segunda)
{
    return strcmp(primeira->codigo, segunda->codigo);
}



/*Esta funcao insere uma reserva na lista de reservas de um voo, 
ordenada lexicograficamente segundo o codigo da reserva*/
void insere_reserva_ordenada(Reserva **pp, char codigo_voo[], Data data_voo,
    char *codigo, int num_passageiros, int (*cmp)(Reserva *l, Reserva *r)) {

    Reserva *nova_reserva; /*Ponteiro para a reserva a ser adicionada*/

    nova_reserva = (Reserva*) malloc(sizeof(Reserva));
    check_memoria(nova_reserva);

    /*Inserir dados na reserva*/
    strcpy(nova_reserva->codigo_voo, codigo_voo);
    nova_reserva->data_voo = data_voo;
    nova_reserva->codigo = codigo;
    nova_reserva->num_passageiros = num_passageiros;

    /*Insere reserva no local correto*/
    while(*pp != NULL)
    {
        {
            if (cmp(*pp, nova_reserva) > 0) break; /*Para quando a nova eh menor*/
        }
        pp = &(*pp)->next;
    }

    nova_reserva->next = *pp;
    *pp = nova_reserva;
}



/*Esta funcao devolve o ponteiro para um voo*/
Voo* voo_reserva(char codigo_voo[], Data data_partida)
{
    int i;

    for(i = 0; i < global_num_voos; i++)
    {
        if(!strcmp(global_vec_voos[i].codigo, codigo_voo) && 
            compara_datas(global_vec_voos[i].data_partida, data_partida) 
            == -TRUE)
        {
            return &global_vec_voos[i];
        }
    }
    return &global_vec_voos[i];
}



/*Esta funcao escreve no stdout <codigoReserva> <numeroPassageiros> para cada 
reserva no voo com  codigo <codigo_voo> na data <data>*/
void comando_R_listar(char codigo_voo[], Data data_voo)
{
    Voo *voo; /*Ponteiro para o voo a ser listado*/
    Reserva *atual; /*Ponteiro para a reserva a ser escrita*/
    
    voo = voo_reserva(codigo_voo, data_voo);
    atual = voo->head; 

    while (atual != NULL) 
    {
        printf("%s %d\n", atual->codigo, atual->num_passageiros);
        atual = atual->next;
    }
}



/*Esta funcao adiciona uma reserva a um voo ou escreve todos as 
reservas de um voo no stdout por ordem lexicografica */
void comando_R()
{
    Reserva reserva; /*Resera a ser testada*/
    char buffer[MAX_INPUT]; /*Local para onde sera lido o codigo da reserva*/
    Voo *voo; /*Ponteiro para o voo da reserva*/

    scanf("%s %02d-%02d-%d", reserva.codigo_voo, &reserva.data_voo.dia, 
        &reserva.data_voo.mes, &reserva.data_voo.ano);

    /*Verificar se o voo da reserva existe no vetor de voos*/
    if(!voo_ja_existe(reserva.codigo_voo, reserva.data_voo))
    {
        printf("%s: flight does not exist\n", reserva.codigo_voo);
        return;
    }

    /*Verifica se a data da reserva eh no passado ou mais de uma ano no futuro*/
    if(compara_datas(global_data, reserva.data_voo) == TRUE 
        || mais_de_ano(global_data, reserva.data_voo))
    {
        printf("invalid date\n");
        return;
    }

    if(getchar() == '\n')
    {
        comando_R_listar(reserva.codigo_voo, reserva.data_voo);
        return;
    }

    scanf("%s %d", buffer, &reserva.num_passageiros);

    /*Passar o codigo do buffer para o ponteiro de codigo*/
    reserva.codigo = le_codigo(buffer);

    /*Encontrar o voo no vetor de voos*/
    voo = voo_reserva(reserva.codigo_voo, reserva.data_voo);

    /*Verificar se o codigo da reserva eh composto por maiusculas e digitos e 
    tem pelo menos 10 caracteres*/
    if(valida_codigo_reserva(reserva.codigo) == FALSE)
    {
        printf("invalid reservation code\n");
        return;
    }

    /*Verificar se ja existe uma reserva com o codigo indicado*/
    if(reserva_ja_existe(reserva.codigo) != NULL)
    {
        printf("%s: flight reservation already used\n", reserva.codigo);
        return;
    }

    /*Verificar se a reserva, a ser criada, excede a capacidade do voo*/
    if(check_num_reservas(reserva.num_passageiros, voo->passageiros) == FALSE)
    {
        printf("too many reservations\n");
        return;
    }

    /*Verifica se o numero de passageiros de uma reserva eh superior a 0*/
    if(reserva.num_passageiros <= 0)
    {
        printf("invalid passenger number\n");
        return;
    }

    /*Subtrai o numero de passageiros da reserva a capacidade do voo*/
    voo->passageiros -= reserva.num_passageiros;

    insere_reserva_ordenada(&voo->head, reserva.codigo_voo, reserva.data_voo, 
        reserva.codigo, reserva.num_passageiros, compara_reservas);
}



/*Esta funcao verifica se existe um voo com o codigo 
<codigo_voo> no vetor de voos*/
int codigo_voo_existe(char codigo_voo[SZ_VOO])
{
    int i;

    for(i = 0; i < global_num_voos; i++)
    {
        if(!strcmp(global_vec_voos[i].codigo, codigo_voo))
        {
            return TRUE;
        }
    }
    return FALSE;
}



/*Esta funcao devolve o ponteiro para o voo onde se encontra uma reserva*/
Voo* voo_de_reserva(char *codigo_reserva)
{
    int i;
    Reserva *atual; /*Ponteiro para a reserva a ser testada*/

    for(i = 0; i < global_num_voos; i++)
    {
        atual = global_vec_voos[i].head;
        while (atual != NULL) 
        {
            if(!strcmp(atual->codigo, codigo_reserva))
            {
                return &global_vec_voos[i];
            }
            atual = atual->next;
        }
    }
    return &global_vec_voos[i];
}



/*Esta funcao elimina uma reserva de uma lista de reservas de um voo*/
void elimina_reserva(Reserva** head_ref, char *codigo_reserva)
{
    Reserva *temp = *head_ref;
    Reserva *anterior;
 
    /*Se tiver que eliminar a head*/
    if (temp != NULL && !strcmp(temp->codigo, codigo_reserva))
    {
        *head_ref = temp->next; 
        free_reserva(temp);
        return;
    }
 
    /*Encontrar a reserva a ser eliminada*/
    while (temp != NULL && strcmp(temp->codigo, codigo_reserva)) 
    {
        anterior = temp;
        temp = temp->next;
    }
 
    anterior->next = temp->next;
    
    free_reserva(temp); 
}



/*Esta funcao elimina todos os voos com o codigo <codigo> do vetor de voos*/
void elimina_voos(char codigo[SZ_VOO])
{
    int i, j, k;
    int eliminar = 0; /*Numero de voos com o mesmo codigo*/

    /*Numero de voos a eliminar*/
    for(i = 0; i < global_num_voos; i++)
    {
        if(!strcmp(global_vec_voos[i].codigo, codigo))
        {
          eliminar++;
        }
    }

    /*"Elimina" os voos com o codigo de voo <codigo>*/
    for(i = 0; i < eliminar; i++)
    {
        for(j = 0; j < global_num_voos; j++)
        {
            if(!strcmp(global_vec_voos[j].codigo, codigo))
            {
                elimina_reservas_voo(&global_vec_voos[j]);
                for(k = j; k < global_num_voos - 1; k++)
                {
                    global_vec_voos[k] = global_vec_voos[k + 1];
                }
                global_num_voos--;
            }
        }
    }
}



/*Esta funcao elimina a reserva com o codigo <codigo> lido do stdin ou elimina 
todos os com esse codigo e todas as reservas associadas aos mesmos*/
void comando_E()
{
    char buffer[MAX_INPUT]; /*Local para onde sera lida a string do stdin*/
    char *codigo; /*Ponteiro para a string do stdin*/
    Voo *voo; /*Possivel voo a ser eliminado*/
    Reserva *reserva; /*Possivel reserva a ser eliminada*/
    int len; /*Comprimento da string lida*/

    scanf("%s", buffer);

    codigo = le_codigo(buffer);

    len = strlen(codigo);

    /*Elimina um voo e todas as reservas do mesmo*/
    if(len <= 6 && codigo_voo_existe(codigo))
    {
        elimina_voos(codigo);
    }
    
    /*Elimina uma reserva em especifico*/
    else if(len >= 10 && (reserva = reserva_ja_existe(codigo)) != NULL)
    {
        voo = voo_de_reserva(codigo);
        voo->passageiros += reserva->num_passageiros;
        elimina_reserva(&voo->head, codigo);
    }

    /*Erro caso o codigo lido nao corresponda nem a um voo nem a uma reserva*/
    else
    {
        printf("not found\n");
        return;
    }

    free(codigo); 
}








/*Funcao principal do programa que le o primeiro char inserido pelo 
utilizador no stdin e corre o comando correspondente*/
int main()
{
    char comando;/*Comando dado pelo utilizador no stdin*/

    while ((comando = getchar()) != EOF)
    {
        switch(comando)
        {
            case('q'):
                limpa_memoria();
                return 0;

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

            case('r'):
                comando_R();
                break;

            case('e'):
                comando_E();
                break;
        }
    }
    return 0;
}