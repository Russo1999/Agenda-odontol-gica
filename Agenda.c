#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define ABERTURA   (8 * 60)    // 08:00
#define FECHAMENTO (18 * 60)   // 18:00

typedef struct Paciente {
    int cod;
    char nome[50];
    char telefone[20];

    struct Paciente *esq, *dir;
} Paciente;

typedef struct NoConsulta {
    int cod_paciente;
    int data;
    int horario;
    int duracao;
    char procedimento[100];

    struct NoConsulta *prox;
    struct NoConsulta *ant;
} NoConsulta;

typedef struct Dentista {
    int cod;
    char nome[50];
    char telefone[20];

    NoConsulta *inicio;
    NoConsulta *fim;

    struct Dentista *prox;
} Dentista;

typedef struct DadosSistema {
    Paciente *paciente;
    Dentista *dentista;
} DadosSistema;

typedef struct ArquivoPaciente {
    int cod;
    char nome[50];
    char telefone[20];
} ArquivoPaciente;

typedef struct ArquivoDentista {
    int cod;
    char nome[50];
    char telefone[20];
} ArquivoDentista;

typedef struct ArquivoConsulta {
    int cod_dentista;
    int cod_paciente;
    int data;
    int horario;
    int duracao;
    char procedimento[100];
} ArquivoConsulta;

void limpar_buffer() {

    int c = getchar();

    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

int ler_inteiro(char *mensagem, int minimo) {

    int valor;
    int lidos;

    while (1) {

        printf("%s", mensagem);
        lidos = scanf("%d", &valor);

        if (lidos == EOF) {
            exit(0);
        }

        limpar_buffer();

        if (lidos == 1 && valor >= minimo) {
            return valor;
        }

        printf("VALOR INVALIDO! TENTE NOVAMENTE.\n");
    }
}

void ler_texto(char *mensagem, char *texto, int tamanho) {

    do {

        printf("%s", mensagem);

        if (fgets(texto, tamanho, stdin) == NULL) {
            exit(0);
        }

        if (strchr(texto, '\n') == NULL) {
            limpar_buffer();
        } else {
            texto[strcspn(texto, "\n")] = '\0';
        }

        if (strlen(texto) == 0) {
            printf("CAMPO OBRIGATORIO!\n");
        }

    } while (strlen(texto) == 0);
}

int ler_data() {

    int dias_mes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    while (1) {

        int data = ler_inteiro("DATA (DDMMAAAA): ", 1);

        int dia = data / 1000000;
        int mes = (data / 10000) % 100;
        int ano = data % 10000;

        if (mes >= 1 && mes <= 12 && ano >= 2000 && ano <= 2100) {

            int maximo = dias_mes[mes - 1];

            if (mes == 2 && ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0)) {
                maximo = 29;
            }

            if (dia >= 1 && dia <= maximo) {
                return data;
            }
        }

        printf("DATA INVALIDA!\n");
    }
}

int para_minutos(int horario) {
    return (horario / 100) * 60 + horario % 100;
}

int ler_horario() {

    while (1) {

        int horario = ler_inteiro("HORARIO (HHMM): ", 0);

        if (horario % 100 < 60 &&
            para_minutos(horario) >= ABERTURA &&
            para_minutos(horario) < FECHAMENTO) {

            return horario;
        }

        printf("HORARIO INVALIDO! ATENDIMENTO DAS 08:00 AS 18:00.\n");
    }
}

void mostrar_data(int data) {
    printf("%02d/%02d/%04d", data / 1000000, (data / 10000) % 100, data % 10000);
}

Paciente *buscar_paciente(Paciente *raiz, int cod) {

    if (raiz == NULL || raiz->cod == cod) {
        return raiz;
    }

    if (cod < raiz->cod) {
        return buscar_paciente(raiz->esq, cod);
    }

    return buscar_paciente(raiz->dir, cod);
}

Paciente *inserir_paciente(Paciente *raiz, Paciente *novo) {

    if (raiz == NULL) {
        return novo;
    }

    if (novo->cod < raiz->cod) {
        raiz->esq = inserir_paciente(raiz->esq, novo);
    } else if (novo->cod > raiz->cod) {
        raiz->dir = inserir_paciente(raiz->dir, novo);
    }

    return raiz;
}

Paciente *remover_paciente(Paciente *raiz, int cod) {

    if (raiz == NULL) {
        return NULL;
    }

    if (cod < raiz->cod) {

        raiz->esq = remover_paciente(raiz->esq, cod);

    } else if (cod > raiz->cod) {

        raiz->dir = remover_paciente(raiz->dir, cod);

    } else {

        if (raiz->esq == NULL) {
            Paciente *filho = raiz->dir;
            free(raiz);
            return filho;
        }

        if (raiz->dir == NULL) {
            Paciente *filho = raiz->esq;
            free(raiz);
            return filho;
        }

        Paciente *menor = raiz->dir;

        while (menor->esq != NULL) {
            menor = menor->esq;
        }

        raiz->cod = menor->cod;
        strcpy(raiz->nome, menor->nome);
        strcpy(raiz->telefone, menor->telefone);

        raiz->dir = remover_paciente(raiz->dir, menor->cod);
    }

    return raiz;
}

void cadastrar_paciente(DadosSistema *dados) {

    int cod = ler_inteiro("\nCODIGO DO PACIENTE: ", 1);

    if (buscar_paciente(dados->paciente, cod) != NULL) {
        printf("\nCODIGO DE PACIENTE JA CADASTRADO!\n");
        return;
    }

    Paciente *novo = malloc(sizeof(Paciente));

    if (novo == NULL) {
        printf("ERRO AO ALOCAR MEMORIA!\n");
        return;
    }

    novo->cod = cod;
    ler_texto("NOME DO PACIENTE: ", novo->nome, 50);
    ler_texto("TELEFONE DO PACIENTE: ", novo->telefone, 20);

    novo->esq = NULL;
    novo->dir = NULL;

    dados->paciente = inserir_paciente(dados->paciente, novo);

    printf("\nPACIENTE CADASTRADO COM SUCESSO!\n");
}

Paciente *pedir_paciente(Paciente *raiz) {

    int cod = ler_inteiro("\nCODIGO DO PACIENTE: ", 1);

    Paciente *paciente = buscar_paciente(raiz, cod);

    if (paciente == NULL) {
        printf("\nPACIENTE NAO ENCONTRADO!\n");
    }

    return paciente;
}

void consultar_paciente(DadosSistema *dados) {

    Paciente *paciente = pedir_paciente(dados->paciente);

    if (paciente == NULL) {
        return;
    }

    printf("\nCODIGO: %d\n", paciente->cod);
    printf("NOME: %s\n", paciente->nome);
    printf("TELEFONE: %s\n", paciente->telefone);
}

void alterar_paciente(DadosSistema *dados) {

    Paciente *paciente = pedir_paciente(dados->paciente);

    if (paciente == NULL) {
        return;
    }

    printf("NOME ATUAL: %s\n", paciente->nome);
    ler_texto("NOVO NOME: ", paciente->nome, 50);

    printf("TELEFONE ATUAL: %s\n", paciente->telefone);
    ler_texto("NOVO TELEFONE: ", paciente->telefone, 20);

    printf("\nPACIENTE ALTERADO COM SUCESSO!\n");
}

void excluir_paciente(DadosSistema *dados) {

    Paciente *paciente = pedir_paciente(dados->paciente);

    if (paciente == NULL) {
        return;
    }

    Dentista *dentista = dados->dentista;

    while (dentista != NULL) {

        NoConsulta *consulta = dentista->inicio;

        while (consulta != NULL) {

            if (consulta->cod_paciente == paciente->cod) {
                printf("\nPACIENTE POSSUI CONSULTAS! CANCELE-AS ANTES.\n");
                return;
            }

            consulta = consulta->prox;
        }

        dentista = dentista->prox;
    }

    dados->paciente = remover_paciente(dados->paciente, paciente->cod);

    printf("\nPACIENTE EXCLUIDO COM SUCESSO!\n");
}

void listar_pacientes(Paciente *raiz) {

    if (raiz == NULL) {
        return;
    }

    listar_pacientes(raiz->esq);

    printf("%d - %s - %s\n", raiz->cod, raiz->nome, raiz->telefone);

    listar_pacientes(raiz->dir);
}

Dentista *buscar_dentista(Dentista *lista, int cod) {

    while (lista != NULL) {

        if (lista->cod == cod) {
            return lista;
        }

        lista = lista->prox;
    }

    return NULL;
}

void inserir_dentista(DadosSistema *dados, Dentista *novo) {

    novo->inicio = NULL;
    novo->fim = NULL;
    novo->prox = NULL;

    if (dados->dentista == NULL) {

        dados->dentista = novo;

    } else {

        Dentista *aux = dados->dentista;

        while (aux->prox != NULL) {
            aux = aux->prox;
        }

        aux->prox = novo;
    }
}

void cadastrar_dentista(DadosSistema *dados) {

    int cod = ler_inteiro("\nCODIGO DO DENTISTA: ", 1);

    if (buscar_dentista(dados->dentista, cod) != NULL) {
        printf("\nCODIGO DE DENTISTA JA CADASTRADO!\n");
        return;
    }

    Dentista *novo = malloc(sizeof(Dentista));

    if (novo == NULL) {
        printf("ERRO AO ALOCAR MEMORIA!\n");
        return;
    }

    novo->cod = cod;
    ler_texto("NOME DO DENTISTA: ", novo->nome, 50);
    ler_texto("TELEFONE DO DENTISTA: ", novo->telefone, 20);

    inserir_dentista(dados, novo);

    printf("\nDENTISTA CADASTRADO COM SUCESSO!\n");
}

void listar_dentistas(Dentista *lista) {

    if (lista == NULL) {
        printf("\nNENHUM DENTISTA CADASTRADO!\n");
        return;
    }

    printf("\n");

    while (lista != NULL) {
        printf("%d - %s - %s\n", lista->cod, lista->nome, lista->telefone);
        lista = lista->prox;
    }
}

Dentista *pedir_dentista(Dentista *lista) {

    int cod = ler_inteiro("\nCODIGO DO DENTISTA: ", 1);

    Dentista *dentista = buscar_dentista(lista, cod);

    if (dentista == NULL) {
        printf("\nDENTISTA NAO ENCONTRADO!\n");
    }

    return dentista;
}

int vem_antes(NoConsulta *a, NoConsulta *b) {

    int data_a = (a->data % 10000) * 10000 + ((a->data / 10000) % 100) * 100 + a->data / 1000000;
    int data_b = (b->data % 10000) * 10000 + ((b->data / 10000) % 100) * 100 + b->data / 1000000;

    if (data_a != data_b) {
        return data_a < data_b;
    }

    return a->horario < b->horario;
}

void inserir_ordenado(Dentista *dentista, NoConsulta *novo) {

    NoConsulta *atual = dentista->inicio;

    while (atual != NULL && vem_antes(atual, novo)) {
        atual = atual->prox;
    }

    novo->prox = atual;

    if (atual == NULL) {
        novo->ant = dentista->fim;
    } else {
        novo->ant = atual->ant;
    }

    if (novo->ant != NULL) {
        novo->ant->prox = novo;
    } else {
        dentista->inicio = novo;
    }

    if (novo->prox != NULL) {
        novo->prox->ant = novo;
    } else {
        dentista->fim = novo;
    }
}

void retirar_consulta(Dentista *dentista, NoConsulta *consulta) {

    if (consulta->ant != NULL) {
        consulta->ant->prox = consulta->prox;
    } else {
        dentista->inicio = consulta->prox;
    }

    if (consulta->prox != NULL) {
        consulta->prox->ant = consulta->ant;
    } else {
        dentista->fim = consulta->ant;
    }
}

NoConsulta *buscar_consulta(Dentista *dentista, int data, int horario) {

    NoConsulta *consulta = dentista->inicio;

    while (consulta != NULL) {

        if (consulta->data == data && consulta->horario == horario) {
            return consulta;
        }

        consulta = consulta->prox;
    }

    return NULL;
}

int tem_conflito(Dentista *dentista, int data, int horario,
                 int duracao, NoConsulta *ignorar) {

    int inicio = para_minutos(horario);
    int fim = inicio + duracao;

    NoConsulta *consulta = dentista->inicio;

    while (consulta != NULL) {

        if (consulta != ignorar && consulta->data == data) {

            int outro_inicio = para_minutos(consulta->horario);
            int outro_fim = outro_inicio + consulta->duracao;

            if (inicio < outro_fim && outro_inicio < fim) {
                return 1;
            }
        }

        consulta = consulta->prox;
    }

    return 0;
}

void mostrar_consulta(NoConsulta *consulta, Paciente *pacientes) {

    Paciente *paciente = buscar_paciente(pacientes, consulta->cod_paciente);

    mostrar_data(consulta->data);
    printf(" - %02d:%02d (%d MIN)\n",
           consulta->horario / 100, consulta->horario % 100, consulta->duracao);

    if (paciente != NULL) {
        printf("PACIENTE: %d - %s\n", paciente->cod, paciente->nome);
    }

    printf("PROCEDIMENTO: %s\n", consulta->procedimento);
}

void agendar(DadosSistema *dados) {

    Dentista *dentista = pedir_dentista(dados->dentista);

    if (dentista == NULL) {
        return;
    }

    Paciente *paciente = pedir_paciente(dados->paciente);

    if (paciente == NULL) {
        return;
    }

    int data = ler_data();
    int horario = ler_horario();
    int duracao = ler_inteiro("DURACAO EM MINUTOS: ", 1);

    if (duracao > FECHAMENTO - para_minutos(horario)) {
        printf("\nA CONSULTA PASSARIA DO HORARIO DE FECHAMENTO!\n");
        return;
    }

    if (tem_conflito(dentista, data, horario, duracao, NULL)) {
        printf("\nHORARIO JA OCUPADO!\n");
        return;
    }

    NoConsulta *novo = malloc(sizeof(NoConsulta));

    if (novo == NULL) {
        printf("\nERRO AO ALOCAR MEMORIA!\n");
        return;
    }

    novo->cod_paciente = paciente->cod;
    novo->data = data;
    novo->horario = horario;
    novo->duracao = duracao;
    ler_texto("PROCEDIMENTO: ", novo->procedimento, 100);

    inserir_ordenado(dentista, novo);

    printf("\nCONSULTA AGENDADA COM SUCESSO!\n");
}

NoConsulta *pedir_consulta(Dentista *dentista) {

    int data = ler_data();
    int horario = ler_horario();

    NoConsulta *consulta = buscar_consulta(dentista, data, horario);

    if (consulta == NULL) {
        printf("\nCONSULTA NAO ENCONTRADA!\n");
    }

    return consulta;
}

void remarcar_consulta(DadosSistema *dados) {

    Dentista *dentista = pedir_dentista(dados->dentista);

    if (dentista == NULL) {
        return;
    }

    printf("\n--- CONSULTA ATUAL ---\n");
    NoConsulta *consulta = pedir_consulta(dentista);

    if (consulta == NULL) {
        return;
    }

    printf("\n--- NOVA DATA E HORARIO ---\n");
    int data = ler_data();
    int horario = ler_horario();

    if (consulta->duracao > FECHAMENTO - para_minutos(horario)) {
        printf("\nA CONSULTA PASSARIA DO HORARIO DE FECHAMENTO!\n");
        return;
    }

    if (tem_conflito(dentista, data, horario, consulta->duracao, consulta)) {
        printf("\nHORARIO JA OCUPADO!\n");
        return;
    }

    retirar_consulta(dentista, consulta);

    consulta->data = data;
    consulta->horario = horario;

    inserir_ordenado(dentista, consulta);

    printf("\nCONSULTA REMARCADA COM SUCESSO!\n");
}

void cancelar_consulta(DadosSistema *dados) {

    Dentista *dentista = pedir_dentista(dados->dentista);

    if (dentista == NULL) {
        return;
    }

    NoConsulta *consulta = pedir_consulta(dentista);

    if (consulta == NULL) {
        return;
    }

    retirar_consulta(dentista, consulta);
    free(consulta);

    printf("\nCONSULTA CANCELADA COM SUCESSO!\n");
}

void consultar_agenda(DadosSistema *dados) {

    Dentista *dentista = pedir_dentista(dados->dentista);

    if (dentista == NULL) {
        return;
    }

    int data = ler_data();

    printf("\n1 - DO PRIMEIRO AO ULTIMO HORARIO\n");
    printf("2 - DO ULTIMO AO PRIMEIRO HORARIO\n");
    int ordem = ler_inteiro("OPCAO: ", 1);

    if (ordem > 2) {
        printf("\nOPCAO INVALIDA!\n");
        return;
    }

    NoConsulta *consulta;
    int encontrou = 0;

    if (ordem == 1) {
        consulta = dentista->inicio;
    } else {
        consulta = dentista->fim;
    }

    printf("\n===== AGENDA DE %s =====\n", dentista->nome);

    while (consulta != NULL) {

        if (consulta->data == data) {
            printf("\n");
            mostrar_consulta(consulta, dados->paciente);
            encontrou = 1;
        }

        if (ordem == 1) {
            consulta = consulta->prox;
        } else {
            consulta = consulta->ant;
        }
    }

    if (encontrou == 0) {
        printf("\nNAO EXISTEM CONSULTAS NESTE DIA!\n");
    }
}

void navegar_agenda(DadosSistema *dados) {

    Dentista *dentista = pedir_dentista(dados->dentista);

    if (dentista == NULL) {
        return;
    }

    int data = ler_data();
    int horario = ler_horario();

    NoConsulta *consulta = NULL;
    NoConsulta *aux = dentista->inicio;

    while (aux != NULL) {

        if (aux->data == data) {

            consulta = aux;

            if (aux->horario >= horario) {
                break;
            }
        }

        aux = aux->prox;
    }

    if (consulta == NULL) {
        printf("\nNAO EXISTEM CONSULTAS NESTE DIA!\n");
        return;
    }

    int op;

    do {

        system("cls");

        printf("====== NAVEGACAO DA AGENDA ======\n");
        printf("DENTISTA: %s\n", dentista->nome);

        printf("\n<< ANTERIOR\n");

        if (consulta->ant != NULL && consulta->ant->data == data) {
            mostrar_consulta(consulta->ant, dados->paciente);
        } else {
            printf("NAO HA CONSULTA ANTERIOR NESTE DIA\n");
        }

        printf("\n== SELECIONADA ==\n");
        mostrar_consulta(consulta, dados->paciente);

        printf("\n>> PROXIMA\n");

        if (consulta->prox != NULL && consulta->prox->data == data) {
            mostrar_consulta(consulta->prox, dados->paciente);
        } else {
            printf("NAO HA PROXIMA CONSULTA NESTE DIA\n");
        }

        printf("\n1 - AVANCAR\n");
        printf("2 - VOLTAR UMA CONSULTA\n");
        printf("0 - SAIR DA NAVEGACAO\n");

        op = ler_inteiro("OPCAO: ", 0);

        if (op == 1 && consulta->prox != NULL && consulta->prox->data == data) {
            consulta = consulta->prox;
        } else if (op == 2 && consulta->ant != NULL && consulta->ant->data == data) {
            consulta = consulta->ant;
        }

    } while (op != 0);
}

void consultar_historico(DadosSistema *dados) {

    Paciente *paciente = pedir_paciente(dados->paciente);

    if (paciente == NULL) {
        return;
    }

    int encontrou = 0;
    Dentista *dentista = dados->dentista;

    printf("\n===== HISTORICO DE %s =====\n", paciente->nome);

    while (dentista != NULL) {

        NoConsulta *consulta = dentista->inicio;

        while (consulta != NULL) {

            if (consulta->cod_paciente == paciente->cod) {
                printf("\nDENTISTA: %s\n", dentista->nome);
                mostrar_consulta(consulta, dados->paciente);
                encontrou = 1;
            }

            consulta = consulta->prox;
        }

        dentista = dentista->prox;
    }

    if (encontrou == 0) {
        printf("\nNENHUMA CONSULTA ENCONTRADA PARA ESTE PACIENTE!\n");
    }
}

void mostrar_intervalo(int inicio, int fim) {
    printf("%02d:%02d AS %02d:%02d (%d MIN)\n",
           inicio / 60, inicio % 60, fim / 60, fim % 60, fim - inicio);
}

void horarios_livres(DadosSistema *dados) {

    Dentista *dentista = pedir_dentista(dados->dentista);

    if (dentista == NULL) {
        return;
    }

    int data = ler_data();
    int duracao = ler_inteiro("DURACAO DESEJADA EM MINUTOS: ", 1);

    int livre = ABERTURA;
    int primeiro = -1;

    NoConsulta *consulta = dentista->inicio;

    printf("\n===== INTERVALOS VAGOS =====\n");

    while (consulta != NULL) {

        if (consulta->data == data) {

            int inicio = para_minutos(consulta->horario);

            if (inicio > livre) {

                mostrar_intervalo(livre, inicio);

                if (primeiro == -1 && inicio - livre >= duracao) {
                    primeiro = livre;
                }
            }

            livre = inicio + consulta->duracao;
        }

        consulta = consulta->prox;
    }

    if (livre < FECHAMENTO) {

        mostrar_intervalo(livre, FECHAMENTO);

        if (primeiro == -1 && FECHAMENTO - livre >= duracao) {
            primeiro = livre;
        }
    }

    if (primeiro == -1) {
        printf("\nNAO HA HORARIO LIVRE COM %d MINUTOS NESTE DIA!\n", duracao);
    } else {
        printf("\nPRIMEIRO HORARIO LIVRE: %02d:%02d\n", primeiro / 60, primeiro % 60);
    }
}

void salvar_pacientes(Paciente *raiz, FILE *arquivo) {

    if (raiz == NULL) {
        return;
    }

    ArquivoPaciente registro = {0};

    registro.cod = raiz->cod;
    strcpy(registro.nome, raiz->nome);
    strcpy(registro.telefone, raiz->telefone);

    fwrite(&registro, sizeof(ArquivoPaciente), 1, arquivo);

    salvar_pacientes(raiz->esq, arquivo);
    salvar_pacientes(raiz->dir, arquivo);
}

void salvar_dados(DadosSistema *dados) {

    FILE *arq_pac = fopen("pacientes.dat", "wb");
    FILE *arq_den = fopen("dentistas.dat", "wb");
    FILE *arq_con = fopen("consultas.dat", "wb");

    if (arq_pac == NULL || arq_den == NULL || arq_con == NULL) {
        printf("\nERRO AO SALVAR OS DADOS!\n");
    } else {

        salvar_pacientes(dados->paciente, arq_pac);

        Dentista *dentista = dados->dentista;

        while (dentista != NULL) {

            ArquivoDentista reg_den = {0};

            reg_den.cod = dentista->cod;
            strcpy(reg_den.nome, dentista->nome);
            strcpy(reg_den.telefone, dentista->telefone);

            fwrite(&reg_den, sizeof(ArquivoDentista), 1, arq_den);

            NoConsulta *consulta = dentista->inicio;

            while (consulta != NULL) {

                ArquivoConsulta reg_con = {0};

                reg_con.cod_dentista = dentista->cod;
                reg_con.cod_paciente = consulta->cod_paciente;
                reg_con.data = consulta->data;
                reg_con.horario = consulta->horario;
                reg_con.duracao = consulta->duracao;
                strcpy(reg_con.procedimento, consulta->procedimento);

                fwrite(&reg_con, sizeof(ArquivoConsulta), 1, arq_con);

                consulta = consulta->prox;
            }

            dentista = dentista->prox;
        }

        printf("\nDADOS SALVOS COM SUCESSO!\n");
    }

    if (arq_pac != NULL) fclose(arq_pac);
    if (arq_den != NULL) fclose(arq_den);
    if (arq_con != NULL) fclose(arq_con);
}

void carregar_pacientes(DadosSistema *dados) {

    FILE *arquivo = fopen("pacientes.dat", "rb");

    if (arquivo == NULL) {
        return;
    }

    ArquivoPaciente registro;

    while (fread(&registro, sizeof(ArquivoPaciente), 1, arquivo) == 1) {

        Paciente *novo = malloc(sizeof(Paciente));

        if (novo == NULL) {
            break;
        }

        novo->cod = registro.cod;
        strcpy(novo->nome, registro.nome);
        strcpy(novo->telefone, registro.telefone);
        novo->esq = NULL;
        novo->dir = NULL;

        dados->paciente = inserir_paciente(dados->paciente, novo);
    }

    fclose(arquivo);
}

void carregar_dentistas(DadosSistema *dados) {

    FILE *arquivo = fopen("dentistas.dat", "rb");

    if (arquivo == NULL) {
        return;
    }

    ArquivoDentista registro;

    while (fread(&registro, sizeof(ArquivoDentista), 1, arquivo) == 1) {

        Dentista *novo = malloc(sizeof(Dentista));

        if (novo == NULL) {
            break;
        }

        novo->cod = registro.cod;
        strcpy(novo->nome, registro.nome);
        strcpy(novo->telefone, registro.telefone);

        inserir_dentista(dados, novo);
    }

    fclose(arquivo);
}

void carregar_consultas(DadosSistema *dados) {

    FILE *arquivo = fopen("consultas.dat", "rb");

    if (arquivo == NULL) {
        return;
    }

    ArquivoConsulta registro;

    while (fread(&registro, sizeof(ArquivoConsulta), 1, arquivo) == 1) {

        Dentista *dentista = buscar_dentista(dados->dentista, registro.cod_dentista);
        NoConsulta *novo = malloc(sizeof(NoConsulta));

        if (dentista == NULL || novo == NULL) {
            free(novo);
            continue;
        }

        novo->cod_paciente = registro.cod_paciente;
        novo->data = registro.data;
        novo->horario = registro.horario;
        novo->duracao = registro.duracao;
        strcpy(novo->procedimento, registro.procedimento);

        inserir_ordenado(dentista, novo);
    }

    fclose(arquivo);
}

void liberar_pacientes(Paciente *raiz) {

    if (raiz == NULL) {
        return;
    }

    liberar_pacientes(raiz->esq);
    liberar_pacientes(raiz->dir);

    free(raiz);
}


void liberar_dentistas(Dentista *lista) {

    while (lista != NULL) {

        Dentista *aux = lista;
        lista = lista->prox;

        NoConsulta *consulta = aux->inicio;

        while (consulta != NULL) {

            NoConsulta *temp = consulta;
            consulta = consulta->prox;

            free(temp);
        }

        free(aux);
    }
}

void menu() {

    int op;

    DadosSistema dados;

    dados.paciente = NULL;
    dados.dentista = NULL;

    carregar_pacientes(&dados);
    carregar_dentistas(&dados);
    carregar_consultas(&dados);

    do {

        system("cls");

        printf("===== AGENDA ODONTO QUEDAS =====\n");

        printf("\n--- PACIENTES ---\n");
        printf(" 1 - CADASTRAR\n");
        printf(" 2 - CONSULTAR\n");
        printf(" 3 - ALTERAR\n");
        printf(" 4 - EXCLUIR\n");
        printf(" 5 - LISTAR TODOS\n");

        printf("\n--- DENTISTAS ---\n");
        printf(" 6 - CADASTRAR\n");
        printf(" 7 - LISTAR TODOS\n");

        printf("\n--- AGENDA ---\n");
        printf(" 8 - AGENDAR CONSULTA\n");
        printf(" 9 - REMARCAR CONSULTA\n");
        printf("10 - CANCELAR CONSULTA\n");
        printf("11 - MOSTRAR AGENDA DO DIA\n");
        printf("12 - NAVEGAR PELA AGENDA\n");
        printf("13 - HISTORICO DO PACIENTE\n");
        printf("14 - HORARIOS LIVRES\n");

        printf("\n 0 - SALVAR E SAIR\n");

        op = ler_inteiro("\nDIGITE A OPCAO: ", 0);

        switch (op) {

            case 1:  cadastrar_paciente(&dados); break;
            case 2:  consultar_paciente(&dados); break;
            case 3:  alterar_paciente(&dados); break;
            case 4:  excluir_paciente(&dados); break;

            case 5:
                if (dados.paciente == NULL) {
                    printf("\nNENHUM PACIENTE CADASTRADO!\n");
                } else {
                    printf("\n");
                    listar_pacientes(dados.paciente);
                }
                break;

            case 6:  cadastrar_dentista(&dados); break;
            case 7:  listar_dentistas(dados.dentista); break;
            case 8:  agendar(&dados); break;
            case 9:  remarcar_consulta(&dados); break;
            case 10: cancelar_consulta(&dados); break;
            case 11: consultar_agenda(&dados); break;
            case 12: navegar_agenda(&dados); break;
            case 13: consultar_historico(&dados); break;
            case 14: horarios_livres(&dados); break;

            case 0:
                salvar_dados(&dados);
                printf("\nFINALIZADO!\n");
                break;

            default:
                printf("\nOPCAO INVALIDA!\n");
                break;
        }

        if (op != 0 && op != 12) {
            printf("\n");
            system("pause");
        }

    } while (op != 0);

    liberar_pacientes(dados.paciente);
    liberar_dentistas(dados.dentista);
}

int main() {

    setlocale(LC_ALL, "Portuguese");

    menu();

    return 0;
}
