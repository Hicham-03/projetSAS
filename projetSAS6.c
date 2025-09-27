#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int id;
    char firstname[31];
    char lastname[31];
    int kitnumber;
    int position;
    int age;
    int goals;
} Joueur;

#define MAX 34
int player_id = 13;
int size = 0;
Joueur players[MAX];

Joueur first12players [12] =   {{1,"RONALDO", "NAZARIO", 9, 4, 48, 414},
                                {2,"LIONEL", "MESSI", 10, 4, 38, 870},
                                {3,"NEYMAR", "DA SILVA", 11, 4, 32, 450},
                                {4,"CRISTIANO", "RONALDO", 7, 4, 40, 890},
                                {5,"DIEGO", "MARADONA", 10, 3, 60, 350},
                                {6,"RUUD", "GULLIT", 8, 3, 63, 175},
                                {7,"ZINEDINE", "ZIDANE", 5, 3, 53, 125},
                                {8,"PAOLO", "MALDINI", 4, 2, 57, 40},
                                {9,"SERGIO", "RAMOS", 3, 2, 39, 130},
                                {10,"FRANZ", "BECKENBAUER", 2, 2, 78, 80},
                                {11,"MANUEL", "NEUER", 1, 1, 39, 0},
                                {12,"GIANNI", "BUFFON", 1, 1, 47, 1}
};

void ToUpper(char *str);
Joueur entring (int ide);
void position_int_to_string(int poste);
void initPlayers();
void add_one_player();
void add_n_players();
void sort_by_lastname();
void sort_by_age();
void sort_by_position();
void update_player_age();
void update_player_position();
void update_player_goals();
void search_by_Lname ();
void search_by_ID ();
void delete_player_using_ID();
void players_number();
void avg_age();
void show_all_players();
void players_more_xgoals();
void min_max_age();
int  ifexist (int num);


int main() {
    int choix; 
    int sousChoix;
    initPlayers();
    do {
        printf("\n**** MENU ****\n");
        printf("1. Ajouter joueur\n");
        printf("2. Afficher joueurs\n");
        printf("3. Rechercher joueur\n");
        printf("4. Modifier un joueur\n"); 
        printf("5. Supprimer joueur\n");
        printf("6. Statistiques\n");
        printf("0. Quitter\n");
        printf("Choix: ");
        scanf("%d",&choix);

        switch (choix) {

            case 1:
                printf("\n--- Ajouter joueur ---\n");
                printf("1. Ajouter un joueur\n");
                printf("2. Ajouter plusieurs joueurs\n");
                printf("Choix: ");
                scanf("%d",&sousChoix);
                if(sousChoix == 1) add_one_player();
                else if(sousChoix == 2) add_n_players();
                else printf("Sous-choix invalide !\n");
                break;

            case 2:
                printf("\n--- Afficher joueurs ---\n");
                printf("1. Afficher tous les joueurs\n");
                printf("2. Trier par nom\n");
                printf("3. Trier par age\n");
                printf("4. Trier par poste\n");
                printf("Choix: ");
                scanf("%d",&sousChoix);
                if(sousChoix == 1) show_all_players();
                else if(sousChoix == 2) 
                { sort_by_lastname(); 
                    show_all_players(); 
                }
                else if(sousChoix == 3) 
                { sort_by_age(); show_all_players(); }
                else if(sousChoix == 4) 
                { sort_by_position(); show_all_players(); }
                else printf("Sous-choix invalide !\n");
                break;

            case 3:
                printf("\n--- Rechercher joueur ---\n");
                printf("1. Rechercher par Nom\n");
                printf("2. Rechercher par ID\n");
                printf("Choix: ");
                scanf("%d",&sousChoix);
                if(sousChoix == 1) search_by_Lname();
                else if(sousChoix == 2) search_by_ID();
                else printf("Sous-choix invalide !\n");
                break;

            case 4:
                printf("\n--- Modifier un joueur ---\n");
                printf("1. Modifier l'age\n");
                printf("2. Modifier le poste\n");
                printf("3. Modifier le nombre de buts\n");
                printf("Choix: ");
                scanf("%d",&sousChoix);
                if(sousChoix == 1) update_player_age();
                else if(sousChoix == 2) update_player_position();
                else if(sousChoix == 3) update_player_goals();
                else printf("Sous-choix invalide !\n");
                break;

            case 5:
                delete_player_using_ID();
                break;

            case 6:
                printf("\n--- Statistiques ---\n");
                printf("1. Nombre de joueurs\n");
                printf("2. Age moyen\n");
                printf("3. Joueurs avec plus de X buts\n");
                printf("4. Joueur le plus jeune et le plus age\n");
                printf("Choix: ");
                scanf("%d",&sousChoix);
                if(sousChoix == 1) players_number();
                else if(sousChoix == 2) avg_age();
                else if(sousChoix == 3) players_more_xgoals();
                else if(sousChoix == 4) min_max_age();
                else printf("Sous-choix invalide !\n");
                break;

            case 0:
                printf("Fin du programme.\n");
                break;

            default:
                printf("Choix invalide !\n");
        }

    } while (choix != 0);

    return 0;
}


void ToUpper(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

Joueur entring (int ide){
    Joueur newplayer;
    newplayer.id = ide;
    printf("Prenom: ");
    scanf(" %30[^\n]", newplayer.firstname);
    ToUpper(newplayer.firstname);
    printf("Nom: ");
    scanf(" %30[^\n]", newplayer.lastname);
    ToUpper(newplayer.lastname);
    do
    {
    printf("Numero de Maillot: ");
    scanf("%d",&newplayer.kitnumber);
    } while (ifexist(newplayer.kitnumber));
    
    printf("Poste :\n1.gardien\n2.defenseur\n3.milieu\n4.attaquant\nEntrez le nombre de poste: ");
    scanf("%d", &newplayer.position);
    printf("Age: ");
    scanf("%d",&newplayer.age);
    printf("Nombre de buts marques par le joueur: ");
    scanf("%d",&newplayer.goals);
    printf("\n--------------------------------------------------------------------------\n");
    return newplayer;
}
void position_int_to_string(int poste) {
    switch (poste) {
        case 1: printf("%-25s","GARDIEN"); break;
        case 2: printf("%-25s","DEFENSEUR"); break;
        case 3: printf("%-25s","MILIEU"); break;
        case 4: printf("%-25s","ATTAQUANT"); break;
        default: printf("%-25s","Position invalide!"); break;
    }
}
void initPlayers(){
    for (int i = 0; i < 12; i++)
    {
        players[i] = first12players[i];
        size++;
    }
    
}
void add_one_player(){
    players[size] = entring(player_id);
    player_id++;
    size++;
}
void add_n_players() {
    int n;
    printf("Combien de joueurs voulez-vous ajouter ? ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        players[size] = entring(player_id);
        player_id++;
        size++;
    }
}
void sort_by_lastname() {
    for (int i = 0; i < size ; i++) {
        for (int j = 0; j < size - 1 ; j++) {
            if (strcmp(players[j].lastname, players[j+1].lastname) > 0) {
                Joueur tmp = players[j];
                players[j] = players[j+1];
                players[j+1] = tmp;
            }
        }
    }
}
void sort_by_age() {
    for (int i = 0; i < size ; i++) {
        for (int j = 0; j < size -1; j++) {
            if (players[j].age > players[j+1].age) {
                Joueur tmp = players[j];
                players[j] = players[j+1];
                players[j+1] = tmp;
            }
        }
    }
}
void sort_by_position() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (players[j].position > players[j+1].position) {
                Joueur tmp = players[j];
                players[j] = players[j+1];
                players[j+1] = tmp;
            }
        }
    }
}
void print_player(Joueur p) {
    char fullname[61];
    strcpy(fullname, p.firstname);
    strcat(fullname, " ");
    strcat(fullname, p.lastname);

    printf("%-6d %-25s %-10d", p.id, fullname, p.kitnumber);
    position_int_to_string(p.position);
    printf(" %-6d %-6d\n", p.age, p.goals);
}
void show_all_players(){
    printf("%-6s %-25s %-10s %-25s %-6s %-6s\n","ID","NOM COMPLET","NUMERO","POSTE","AGE","BUTS");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        print_player(players[i]);
    }
}
void search_by_Lname (){
    char sLname [30];
    printf("Entre le nome du joueur: ");
    scanf(" %30[^\n]", sLname);
    ToUpper(sLname);
    for (int i = 0; i < size; i++) {
        if (strcmp(players[i].lastname,sLname)==0) {   
            printf("\n%-6s %-25s %-10s %-25s %-6s %-6s\n","ID","NOM COMPLET","NUMERO","POSTE","AGE","BUTS");
            printf("--------------------------------------------------------------------------\n");
            print_player(players[i]);
            break;
        }
    }
}
void search_by_ID () {
    int sid;
    printf("Entre l id du joueur: ");
    scanf("%d", &sid);
    for (int i = 0; i < size; i++) {
        if (players[i].id==sid) {   
            printf("\n%-6s %-25s %-10s %-25s %-6s %-6s\n","ID","NOM COMPLET","NUMERO","POSTE","AGE","BUTS");
            printf("--------------------------------------------------------------------------\n");
            print_player(players[i]);
            break;
        }
    }
}
void update_player_age() {
    char puLname [30];
    int newuAge;
    int i;
    printf("Entrez le nome du joueur: ");
    scanf(" %30[^\n]", puLname);
    ToUpper(puLname);
    printf("Entrez le nouveau age: ");
    scanf("%d",&newuAge);
    for (i = 0; i < size; i++) {
        if (strcmp(players[i].lastname,puLname)==0) {
            printf("\nLe joueur avant la modification.\n\n");
            print_player(players[i]);
            players[i].age = newuAge;
            printf("\nLe joueur apres la modification.\n\n");
            print_player(players[i]);
            break;
        }
    }
}
void update_player_position() {
    char puLname [30];
    int newupostion;
    int i;
    printf("Entrez le nome du joueur: ");
    scanf(" %30[^\n]", puLname);
    ToUpper(puLname);
    printf("Poste :\n1.gardien\n2.defenseur\n3.milieu\n4.attaquant\nEntrez le nombre de nouveau poste: ");
    scanf("%d",&newupostion);
    for (i = 0; i < size; i++) {
        if (strcmp(players[i].lastname,puLname)==0) {
            printf("\nLe joueur avant la modification.\n\n");
            print_player(players[i]);
            players[i].position = newupostion;
            printf("\nLe joueur apres la modification.\n\n");
            print_player(players[i]);
            break;
        }
    }
}
void update_player_goals() {
    char puLname [30];
    int newuGoals;
    int i;
    printf("Entrez le nome du joueur: ");
    scanf(" %30[^\n]", puLname);
    ToUpper(puLname);
    printf("Entrez le nouveau nombre de buts: ");
    scanf("%d",&newuGoals);
    for (i = 0; i < size; i++) {
        if (strcmp(players[i].lastname,puLname)==0) {
            printf("\nLe joueur avant la modification.\n\n");
            print_player(players[i]);
            players[i].goals = newuGoals;
            printf("\nLe joueur apres la modification.\n\n");
            print_player(players[i]);
            break;
        }
    }
}
void delete_player_using_ID() {
    int id;
    printf("Entrer identifiant du joueur a supprimer : ");
    scanf("%d", &id);
    for (int i = 0; i < size; i++) {
        if (players[i].id == id) {
            for (int j = i; j < size - 1; j++) {
                players[j] = players[j + 1];
            }
            size--; 
            printf("Joueur avec ID %d supprime avec succes.\n", id);
            return;
        }
    }
    printf("Aucun joueur trouve avec ID %d.\n", id);
}
void players_number() {
    printf("Le nombre des joueurs est: %d.",size);
}
void avg_age() {
    float somme = 0;
    for (int i = 0; i < size; i++) {
        somme+=players[i].age;
    }
    printf("L age moyenne des joueurs est: %.2f.",somme/size);
}
void players_more_xgoals() {
    int xgoals;
    printf("Entrez le nombre de but: ");
    scanf("%d",&xgoals);
    printf("----------------------Les joueurs ayant marqué plus de %d buts----------------------------\n\n",xgoals);
    for (int i = 0; i < size; i++) {
        if (players[i].goals>xgoals) {
            print_player(players[i]);
        }
    }
}
void min_max_age() {
    int max = 0;
    int min = 0;
    int i;
    for (i = 1; i < size; i++) {
        if (players[i].age<players[min].age) {
            min = i;
        }
    }
    for (i = 1; i < size; i++) {
        if (players[i].age>players[max].age) {
            max = i;
        }
    }
    printf("\nLe joueur le plus jeune\n\n");
    print_player(players[min]);
    printf("\nLe joueur le plus age\n\n");
    print_player(players[max]);
}
// Mise en situation :
int  ifexist (int num){
    int exist = 0;
    for (int i = 0; i < size; i++)
    {
        if (players[i].kitnumber == num)
        {
            exist = 1;
            return exist;
        }
         
         
    }
    return exist;
}
