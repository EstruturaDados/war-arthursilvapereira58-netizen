#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da estrutura para representar um Território
typedef struct {
    char nome[30];
    char cor[10]; // Cor do jogador que domina o território
    int tropas;
} Territorio;

// --- Protótipos das Funções ---

// Funções de Inicialização e Alocação
void inicializarJogo(Territorio** mapa, int* numTerritorios, char*** missoes, int* totalMissoes, char** missaoJogador1, char** missaoJogador2);

// Funções de Missão
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
void exibirMissao(char* missao);
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador);

// Funções de Jogo
void exibirMapa(Territorio* mapa, int tamanho);
void atacar(Territorio* atacante, Territorio* defensor);
void simularTurno(Territorio* mapa, int numTerritorios, char* corJogador, char* missaoJogador);

// Funções de Limpeza
void liberarMemoria(Territorio* mapa, char** missoes, char* missaoJogador1, char* missaoJogador2);

// --- Implementação da Função Principal ---

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    // Variáveis do Jogo
    Territorio* mapa = NULL;
    int numTerritorios = 0;
    char** vetorMissoes = NULL;
    int totalMissoes = 0;

    // Missões dos Jogadores (alocadas dinamicamente)
    char* missaoJogador1 = NULL; // Jogador 1 (Cor: Verde)
    char* missaoJogador2 = NULL; // Jogador 2 (Cor: Azul)
    
    // As cores são definidas aqui para uso nas funções
    char corJogador1[] = "Verde";
    char corJogador2[] = "Azul";

    // 1. Inicialização do Jogo, Alocação de Memória e Atribuição de Missões
    inicializarJogo(&mapa, &numTerritorios, &vetorMissoes, &totalMissoes, &missaoJogador1, &missaoJogador2);

    printf("===========================================\n");
    printf("         🚀 WAR ESTRUTURADO 🚀\n");
    printf("===========================================\n");

    // 2. Exibição da Missão (Passagem por Valor)
    printf("\n### Missão do Jogador 1 (%s) ###\n", corJogador1);
    exibirMissao(missaoJogador1);
    printf("\n### Missão do Jogador 2 (%s) ###\n", corJogador2);
    exibirMissao(missaoJogador2);
    
    printf("\n--- O Jogo Começa! ---\n");
    
    // 3. Loop Principal do Jogo
    int turno = 1;
    int vencedor = 0; // 0: Ninguém, 1: Jogador 1, 2: Jogador 2

    do {
        printf("\n\n--- ⚔️ TURNO %d ⚔️ ---\n", turno);
        exibirMapa(mapa, numTerritorios);
        
        // --- Turno do Jogador 1 (Verde) ---
        printf("\n== Jogador 1 (%s): Ataca! ==\n", corJogador1);
        // Lógica de ataque simplificada: Jogador 1 ataca o Território 3 (se for inimigo)
        simularTurno(mapa, numTerritorios, corJogador1, missaoJogador1);
        
        // 4. Verificação da Missão (Verificação Condicional)
        if (verificarMissao(missaoJogador1, mapa, numTerritorios, corJogador1)) {
            printf("\n\n🎉🎉 **JOGADOR 1 (%s) CUMPRIU SUA MISSÃO E VENCEU O JOGO!** 🎉🎉\n", corJogador1);
            vencedor = 1;
            break;
        }

        // --- Turno do Jogador 2 (Azul) ---
        printf("\n== Jogador 2 (%s): Ataca! ==\n", corJogador2);
        // Lógica de ataque simplificada: Jogador 2 ataca o Território 1 (se for inimigo)
        simularTurno(mapa, numTerritorios, corJogador2, missaoJogador2);

        // 4. Verificação da Missão (Verificação Condicional)
        if (verificarMissao(missaoJogador2, mapa, numTerritorios, corJogador2)) {
            printf("\n\n🎉🎉 **JOGADOR 2 (%s) CUMPRIU SUA MISSÃO E VENCEU O JOGO!** 🎉🎉\n", corJogador2);
            vencedor = 2;
            break;
        }
        
        turno++;
        // Adiciona um limite para evitar loop infinito em uma simulação simples
        if (turno > 5) {
            printf("\n--- Limite de turnos atingido. Fim do jogo sem vencedor por missão. ---\n");
            break;
        }

    } while (vencedor == 0);

    // 5. Liberação de Memória
    liberarMemoria(mapa, vetorMissoes, missaoJogador1, missaoJogador2);
    
    return 0;
}

// --- Implementação das Funções Auxiliares ---

/**
 * @brief Inicializa o mapa, as missões e atribui missões aos jogadores.
 * @param mapa Ponteiro para o ponteiro do vetor de Territórios (passagem por referência).
 * @param numTerritorios Ponteiro para o número de territórios.
 * @param missoes Ponteiro para o ponteiro do vetor de strings de missões.
 * @param totalMissoes Ponteiro para o número total de missões.
 * @param missaoJogador1 Ponteiro para o ponteiro da string da missão do Jogador 1 (alocação dinâmica).
 * @param missaoJogador2 Ponteiro para o ponteiro da string da missão do Jogador 2 (alocação dinâmica).
 */
void inicializarJogo(Territorio** mapa, int* numTerritorios, char*** missoes, int* totalMissoes, char** missaoJogador1, char** missaoJogador2) {
    
    // --- Criação do Vetor de Missões (Requisito Funcional) ---
    // O vetor de strings é criado como um array estático de ponteiros para strings literais
    char* missoesEstaticas[] = {
        "Conquistar 3 territórios seguidos.",
        "Eliminar todas as tropas da cor Vermelha.", // Não usada, mas para teste
        "Conquistar e manter 4 territórios.",
        "Ter um território com 6 ou mais tropas.",
        "Conquistar o território 'América do Sul'." // Não usada, mas para teste
    };
    *totalMissoes = sizeof(missoesEstaticas) / sizeof(missoesEstaticas[0]);
    *missoes = missoesEstaticas; // O ponteiro aponta para o vetor estático

    // --- Inicialização do Mapa (Alocação Dinâmica com calloc) ---
    *numTerritorios = 5;
    *mapa = (Territorio*)calloc(*numTerritorios, sizeof(Territorio));
    if (*mapa == NULL) {
        perror("Erro na alocação do mapa");
        exit(EXIT_FAILURE);
    }
    
    // Configuração inicial dos territórios
    strcpy((*mapa)[0].nome, "Brasil");
    strcpy((*mapa)[0].cor, "Verde"); // Jogador 1
    (*mapa)[0].tropas = 3;
    
    strcpy((*mapa)[1].nome, "Argentina");
    strcpy((*mapa)[1].cor, "Verde"); // Jogador 1
    (*mapa)[1].tropas = 2;
    
    strcpy((*mapa)[2].nome, "Peru");
    strcpy((*mapa)[2].cor, "Azul"); // Jogador 2
    (*mapa)[2].tropas = 3;
    
    strcpy((*mapa)[3].nome, "Venezuela");
    strcpy((*mapa)[3].cor, "Azul"); // Jogador 2
    (*mapa)[3].tropas = 2;
    
    strcpy((*mapa)[4].nome, "Colombia");
    strcpy((*mapa)[4].cor, "Azul"); // Jogador 2
    (*mapa)[4].tropas = 1;

    // --- Armazenamento Dinâmico e Atribuição de Missão (Requisito Funcional e Não-Funcional) ---
    // Aloca a memória para a string de missão de cada jogador (tamanho máximo da maior string + 1)
    int maxLen = 0;
    for(int i = 0; i < *totalMissoes; i++) {
        if (strlen((*missoes)[i]) > maxLen) {
            maxLen = strlen((*missoes)[i]);
        }
    }
    
    *missaoJogador1 = (char*)malloc(maxLen + 1);
    *missaoJogador2 = (char*)malloc(maxLen + 1);

    if (*missaoJogador1 == NULL || *missaoJogador2 == NULL) {
        perror("Erro na alocação das missões");
        liberarMemoria(*mapa, *missoes, *missaoJogador1, *missaoJogador2);
        exit(EXIT_FAILURE);
    }

    // Atribuição da Missão (Passagem por Referência para o destino)
    atribuirMissao(*missaoJogador1, *missoes, *totalMissoes);
    atribuirMissao(*missaoJogador2, *missoes, *totalMissoes);
}

/**
 * @brief Sorteia uma missão do vetor e a copia para o destino.
 * @param destino Ponteiro para onde a string da missão será copiada (Passagem por Referência).
 * @param missoes Vetor de strings de missões disponíveis.
 * @param totalMissoes Número total de missões no vetor.
 */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    // Sorteia um índice aleatório
    int indiceSorteado = rand() % totalMissoes;
    
    // Copia a missão sorteada para a variável de missão do jogador
    // Requisito: usar strcpy
    strcpy(destino, missoes[indiceSorteado]);
}

/**
 * @brief Exibe a missão de um jogador.
 * @param missao A string da missão (Passagem por Valor, pois o conteúdo não é alterado).
 */
void exibirMissao(char* missao) {
    printf("   - Objetivo: %s\n", missao);
}

/**
 * @brief Avalia se a missão do jogador foi cumprida.
 * @param missao A string da missão a ser verificada (Passagem por Referência).
 * @param mapa O vetor de territórios.
 * @param tamanho O número de territórios no mapa.
 * @param corJogador A cor do jogador.
 * @return 1 se a missão foi cumprida, 0 caso contrário.
 */
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador) {
    // Lógica simples inicial de verificação baseada na string da missão.

    // Missão 1: "Conquistar 3 territórios seguidos." -> Simplificação: Conquistar 3 territórios no total.
    if (strstr(missao, "Conquistar 3 territórios") != NULL) {
        int count = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                count++;
            }
        }
        // Condição de vitória simples: Se o jogador domina 3 ou mais territórios
        return count >= 3;
    } 
    
    // Missão 2: "Conquistar e manter 4 territórios." -> Simplificação: Conquistar 4 territórios no total.
    if (strstr(missao, "Conquistar e manter 4 territórios") != NULL) {
        int count = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                count++;
            }
        }
        // Condição de vitória simples: Se o jogador domina 4 ou mais territórios
        return count >= 4;
    }
    
    // Missão 3: "Ter um território com 6 ou mais tropas."
     if (strstr(missao, "Ter um território com 6 ou mais tropas") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0 && mapa[i].tropas >= 6) {
                return 1; // Missão cumprida
            }
        }
        return 0;
    }
    
    // Outras missões não implementadas para verificação simples
    return 0;
}

/**
 * @brief Exibe o estado atual de todos os territórios.
 * @param mapa O vetor de territórios.
 * @param tamanho O número de territórios.
 */
void exibirMapa(Territorio* mapa, int tamanho) {
    printf("\n--- Estado Atual do Mapa ---\n");
    for (int i = 0; i < tamanho; i++) {
        printf(" %d. %-15s | Dominio: %-5s | Tropas: %d\n", 
               i+1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}

/**
 * @brief Simula um ataque entre dois territórios.
 * @param atacante Ponteiro para o território atacante.
 * @param defensor Ponteiro para o território defensor.
 */
void atacar(Territorio* atacante, Territorio* defensor) {
    // Requisito: Validar ataque para territórios inimigos
    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("   ⚠️ ATENÇÃO: Não é possível atacar um território amigo!\n");
        return;
    }
    
    if (atacante->tropas <= 1) {
        printf("   ⚠️ ATENÇÃO: O território %s tem tropas insuficientes para atacar (min: 2).\n", atacante->nome);
        return;
    }

    // Simulação de rolagem de dados (valores entre 1 e 6)
    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("   🎲 Ataque de %s (%s, %d tropas) contra %s (%s, %d tropas)\n",
           atacante->nome, atacante->cor, atacante->tropas, defensor->nome, defensor->cor, defensor->tropas);
    printf("     Resultados: Atacante (%d) vs. Defensor (%d)\n", dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        // Atacante vence
        printf("   ✅ O atacante venceu! Tropas transferidas.\n");
        
        // Atualização de campos: Transfere cor e metade das tropas
        int tropasTransferidas = atacante->tropas / 2;
        
        // O defensor perde todas as tropas e muda de cor
        defensor->tropas = tropasTransferidas;
        strcpy(defensor->cor, atacante->cor);
        
        // O atacante perde as tropas transferidas
        atacante->tropas -= tropasTransferidas;
        
    } else {
        // Defensor vence ou empate (considerado vitória do defensor no War)
        printf("   ❌ O defensor venceu! Atacante perdeu 1 tropa.\n");
        
        // Atualização de campos: Atacante perde uma tropa
        atacante->tropas -= 1;
        if (atacante->tropas < 1) {
            // Em um jogo real, o território seria conquistado por outro
            // Simplificação: o território fica com 1 tropa e a cor original
            atacante->tropas = 1;
        }
    }
}

/**
 * @brief Simula um turno simplificado para um jogador.
 * @param mapa O vetor de territórios.
 * @param numTerritorios O número de territórios.
 * @param corJogador A cor do jogador ativo.
 * @param missaoJogador A missão do jogador ativo.
 */
void simularTurno(Territorio* mapa, int numTerritorios, char* corJogador, char* missaoJogador) {
    // Lógica simplificada: O jogador tenta atacar o primeiro território inimigo que encontrar.
    
    Territorio* atacante = NULL;
    Territorio* defensor = NULL;
    
    // 1. Encontrar um território atacante do jogador
    for (int i = 0; i < numTerritorios; i++) {
        if (strcmp(mapa[i].cor, corJogador) == 0 && mapa[i].tropas > 1) {
            atacante = &mapa[i];
            break; 
        }
    }
    
    if (atacante == NULL) {
        printf("   Nenhum território de %s tem tropas suficientes para atacar.\n", corJogador);
        return;
    }

    // 2. Encontrar um território defensor inimigo
    for (int i = 0; i < numTerritorios; i++) {
        if (strcmp(mapa[i].cor, corJogador) != 0) {
            defensor = &mapa[i];
            break; 
        }
    }
    
    if (defensor == NULL) {
        printf("   O jogador %s dominou todos os territórios disponíveis.\n", corJogador);
        return;
    }

    // 3. Executar o ataque
    atacar(atacante, defensor);
}

/**
 * @brief Libera toda a memória alocada dinamicamente.
 * @param mapa Ponteiro para o vetor de Territórios.
 * @param missoes Vetor de ponteiros de strings (apenas o mapa e as missões dos jogadores foram alocados com malloc/calloc).
 * @param missaoJogador1 Ponteiro para a string da missão do Jogador 1.
 * @param missaoJogador2 Ponteiro para a string da missão do Jogador 2.
 */
void liberarMemoria(Territorio* mapa, char** missoes, char* missaoJogador1, char* missaoJogador2) {
    printf("\n--- 🧹 Liberando memória alocada dinamicamente... 🧹 ---\n");
    
    // Libera o vetor de territórios alocado com calloc
    if (mapa != NULL) {
        free(mapa);
        printf("   Memória do mapa liberada.\n");
    }

    // Libera a memória das strings de missão dos jogadores alocadas com malloc
    if (missaoJogador1 != NULL) {
        free(missaoJogador1);
        printf("   Memória da missão do Jogador 1 liberada.\n");
    }
    
    if (missaoJogador2 != NULL) {
        free(missaoJogador2);
        printf("   Memória da missão do Jogador 2 liberada.\n");
    }
    
    // As missões estáticas (vetor 'missoesEstaticas') não foram alocadas dinamicamente
    // e não precisam ser liberadas.
    
    printf("--- Memória liberada com sucesso! ---\n");
}
