#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TERRITORY 5
#define MAX_STRING 20

typedef struct {
    char name[MAX_STRING];
    char color[MAX_STRING];
    int troop;
    int live; // 0 -> no; 1 -> yes;
} Territory;

int showMenu() {
    int num;

    system("cls");
    printf(" ***** WAR *****\n\n");
    printf("1 - Iniciar\n");
    printf("2 - Configuracoes\n");
    printf("3 - Sair\n");
    printf("\nDigite um numero: ");
    scanf("%d", &num);

    return num;
}

Territory createTerritory(int number) {
    Territory territory;

    printf("\n--- Cadastrando Territorio %d ---\n", number);
    printf("Nome do Territorio: ");
    scanf("%s", territory.name);
    printf("Cor do Exercito (ex: Azul, Verde): ");
    scanf("%s", territory.color);
    printf("Numero de Tropas: ");
    scanf("%d", &territory.troop);

    territory.live = 1;

    return territory;
}

void showTerritories(Territory *territories, int numberOfTerritories) {
    printf("\n============================================\n");
    printf("        MAPA DO MUNDO - ESTADO ATUAL\n");
    printf("============================================\n\n");

    for (int i = 0; i < numberOfTerritories; i++) {
        printf("%d. %s (Exercito %s, Tropas: %d) %s\n", 
            i + 1, 
            territories[i].name, 
            territories[i].color, 
            territories[i].troop,
            territories[i].live ? "" : "[Derrotado]");
    }

    printf("\n");
}

int getRandomNumber(int maxNumber) {
    return rand() % maxNumber + 1;
}

Territory * runTurn(Territory *territories, int numberOfTerritories) {
    int attackerIndex;
    int defenderIndex;
    int loop = 1;

    printf("--- FASE DE ATAQUE ---\n");

    while(loop) {
        printf("Escolha o territorio atacante (1 a %d, ou 0 para sair): ", numberOfTerritories);
        scanf("%d", &attackerIndex);

        if (attackerIndex > 0 && attackerIndex <= numberOfTerritories && territories[attackerIndex - 1].live) {
            loop = 0;
        } else {
            printf("Numero invalido!\n\n");
        }

        if (attackerIndex == 0) {
            printf("\n-> Saindo...\n");
            system("pause");
            exit(0);
        }

        attackerIndex--;
    }

    loop = 1;

    while (loop) {
        printf("Escolha o territorio defensor: ");
        scanf("%d", &defenderIndex);
        
        if (
            defenderIndex > 0 && 
            defenderIndex <= numberOfTerritories && 
            territories[defenderIndex - 1].live && 
            defenderIndex != attackerIndex + 1
        ) {
            loop = 0;
        } else {
            printf("Numero invalido!\n\n");
        }

        defenderIndex--;
    }

    int attackerRandomNumber = getRandomNumber(numberOfTerritories);
    int defenderRandomNumber = getRandomNumber(numberOfTerritories);

    printf("\n--- RESULTADO DA BATALHA ---\n");
    printf("O atacante %s rolou um dado e tirou: %d\n", territories[attackerIndex].name, attackerRandomNumber);
    printf("O defensor %s rolou um dado e tirou: %d\n", territories[defenderIndex].name, defenderRandomNumber);

    if (attackerRandomNumber > defenderRandomNumber) {
        printf("VITORIA DO ATAQUE! O defensor perdeu 1 tropa.\n\n");
        territories[defenderIndex].troop--;
    } else if (attackerRandomNumber < defenderRandomNumber) {
        printf("VITORIA DA DEFESA! O atacante perdeu 1 tropa.\n\n");
        territories[attackerIndex].troop--;
    } else {
        printf("EMPATE! Nenhum territorio perdeu tropas.\n\n");
    }

    if (territories[defenderIndex].troop == 0) {
        printf("CONQUISTA! O territorio %s foi dominado pelo Exercito %s!\n", 
            territories[defenderIndex].name, 
            territories[attackerIndex].color);
        territories[defenderIndex].live = 0;        
    }

    if (territories[attackerIndex].troop == 0) {
        printf("CONQUISTA! O territorio %s foi dominado pelo Exercito %s!\n", 
            territories[attackerIndex].name, 
            territories[defenderIndex].color);
        territories[attackerIndex].live = 0;
    }
    
    return territories;
}

int verifyWinner(Territory *territories, int numberOfTerritories) {
    int lives = 0;
    int lastTerritoryLive;

    for (int i = 0; i < numberOfTerritories; i++) {
        if (territories[i].live) {
            lastTerritoryLive = i;
            lives++;
        }
    }

    if (lives == 1) {
        printf("\n\n********************************\n\n");
        printf(">>> A %s ganhou o jogo!\n\n", territories[lastTerritoryLive].name);
        printf("********************************\n");
        return 1;
    }

    return 0;
}

void startGame(int numberOfTerritories) {
    Territory *territories;
    territories = (Territory *) calloc(numberOfTerritories, sizeof(Territory));
    int loop = 1;

    for (int i = 0; i < numberOfTerritories; i++) {
        territories[i] = createTerritory(i + 1);
    }

    while (loop) {
        showTerritories(territories, numberOfTerritories);
        territories = runTurn(territories, numberOfTerritories);
        system("pause");

        if (verifyWinner(territories, numberOfTerritories)) {
            loop = 0;
        }
    }

    printf("\nLimpando memoria...\n");
    free(territories);
    printf("Jogo encerrado!\n\n");
    system("pause");
}

int main() {
    int numberOfTerritories;

    srand(time(0));
    numberOfTerritories = MAX_TERRITORY;

    while (1) {
        switch (showMenu()) {
            case 1:
                startGame(numberOfTerritories);
                break;
            case 2:
                printf("-> Configuracoes\n\n");

                int loop = 1;

                while (loop) {
                    int configInput;
                    printf("Digite o numero total de tropas [%d]: ", numberOfTerritories);
                    scanf("%d", &configInput);

                    if (configInput > 1) {
                        numberOfTerritories = configInput;
                        loop = 0;
                    } else {
                        printf("Numero invalido!\n\n");
                    }
                }

                printf("Numero de tropas atualizado para %d\n\n", numberOfTerritories);
                system("pause");
                break;
            case 3:
                printf("-> Sair\n\n");
                system("pause");
                return 0;

            default:
                printf("Numero invalido!\n");
                system("pause");
                break;
        }
    }

    return 0;
}
