
#include <time.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
//tache 1 : _______________________________*****________________________________
typedef enum 
{
    AVANCER,
    RECULER,
    TOURNER_GAUCHE,
    TOURNER_DROITE,
    ARRET_URGENCE,
    OBSTACLE_PASSABLE // notre tache 
}mvt;
typedef enum 
{
    NORMALE,
    URGENTE
}priorite; 
typedef struct 
{
    mvt type_mvt;
    priorite priorite;
    int vitesse;
    int duree;
}commande ;
//******************************** START QUEUE ********************************
typedef struct Node 
{
    commande value;
    struct Node *next;
}Node;
typedef struct 
{
    Node *head;
    Node *tail;
    int size;
}Queue;
Queue *create_queue(){
    Queue *q;
    q=malloc(sizeof(Queue));
    (*q).tail=NULL;
    (*q).head=NULL;
    (*q).size=0;
    return q;
}
int queue_size(Queue *q){
    return q->size;
}
bool is_empty(Queue *q){
    return (q->size == 0) ;
}
commande peek(Queue *q,bool *status){
    commande vide ={0};
    if (is_empty(q)){
        *status=false; 
        return vide;
    }
    *status = true;
    return q->head->value;
}
int enqueue(Queue *q,commande value){
    Node *N =malloc(sizeof(Node));
    N->value=value;
    N->next=NULL;
    if (is_empty(q)){
        q->head=N;
    }else{
        q->tail->next=N;
    }
    q->tail=N;
    q->size++ ;
    return 0;
}
commande dequeue(Queue *q,bool *status){
    commande value = {0};
    if (is_empty(q)){
        *status = false;
        return value;
    }
    *status = true;
    Node *p = q->head;
    value = p->value;
    q->head = p->next;
    if (q->head == NULL) q->tail = NULL;
    free(p);
    q->size--;
    return value;
}
void destroy_queue(Queue *q){
    Node *currentNode=q->head;
    while (currentNode){
        Node *temp = currentNode;
        currentNode=currentNode->next;
        free(temp);
    }
    free(q);
}
// ******************************** END QUEUE ********************************
//les deux files :
Queue *normale;
Queue *urgente;
// Tache 2:_______________________________*****________________________________
int ajouter_commande_normale(commande com){
    enqueue(normale,com);
    return 0;
};
int ajouter_commande_urgente(commande com){
    enqueue(urgente,com);
    return 0;
};
commande prendre_prochaine_commande(){
    int m;
    commande com;
    printf("donner le type de mvt :\n");
    printf("1. avancer\n");
    printf("2. reculer\n");
    printf("3.tourner gauche\n");
    printf("4. tourner droite\n");
    printf("5. arret urgence\n");
    scanf("%d",&m);
    switch (m)
    {
    case 1:
        com.type_mvt=AVANCER;
        break;
    case 2 :
        com.type_mvt = RECULER;
        break;
    case 3 :
        com.type_mvt = TOURNER_GAUCHE;
        break;
    case 4 :
        com.type_mvt = TOURNER_DROITE;
        break;
    case 5 : 
        com.type_mvt = ARRET_URGENCE;
        break;
    default:
        printf("ERRURE de saisire de type de  mvt");
        break;
    }
    int prio;
    printf("Donner la priorite du commande \n");
    printf("1. NORMALE\n");
    printf("1. URGENTE\n");
    scanf("%d",&prio);
    switch (prio)
    {
    case 1:
        com.priorite =NORMALE;
        break;
    case 2 :
        com.priorite = URGENTE;
        break;
    default:
        printf("ERRURE de saisire du priorite");
        break;
    }
    printf("donner la duree de commande\n");
    scanf("%d",&com.duree);
    printf("Donner la vitesse du mvt\n");
    scanf("%d",&com.vitesse);
    return com;
}
//tache 3 :_______________________________*****________________________________
int capteure(){
    return rand()%2;
}
int arret_urgente(int *l){
    commande set[8]={
        {ARRET_URGENCE,URGENTE,0,0},
        {TOURNER_DROITE,URGENTE,0,3},
        {AVANCER,URGENTE,10,3},
        {TOURNER_GAUCHE,URGENTE,0,3},
        {AVANCER,URGENTE,10,3},
        {TOURNER_GAUCHE,URGENTE,0,3},
        {AVANCER,URGENTE,10,3},
        {TOURNER_DROITE,URGENTE,0,3},
    };
    for (int i = 0;i<8;i++){
        enqueue(urgente,set[i]);
    };
    //si le robot passe l'obstacle cette mvt est considéré comme une seule pas
    int *p=l;
    *p=*p-1;
    return 0;
}
//tache 4&5 :_______________________________*****________________________________
// ______________timespam______________ :
void timespam(char t[], int s, char res[]) {
    int H = (t[0]-'0')*10 + (t[1]-'0');
    int M = (t[3]-'0')*10 + (t[4]-'0');
    int S = (t[6]-'0')*10 + (t[7]-'0');

    int TOT_s = H*3600 + M*60 + S + s;

    H = TOT_s / 3600;
    M = (TOT_s % 3600) / 60;
    S = TOT_s % 60;

    sprintf(res, "%02d:%02d:%02d", H, M, S);
}
int Executer_suvgarde_Com(){
    commande com;
    bool status_urg;
    bool status_normale;
    FILE *pF = fopen("fichier journal_robot.txt","w");
    char time_deb[9];
    printf("Donner la date du debut dont la format est hh:mm:ss \n");
    scanf("%s",time_deb);
    char t[9];
    strcpy(t,time_deb);
    char res[92];
    strcpy(res,time_deb);
    while(is_empty(urgente) != true){
        com = dequeue(urgente,&status_urg);
        switch (com.type_mvt){
            case AVANCER :
                fprintf(pF,"[%s] [ COMMANDE URGENT : avancer avec une vitesse %d pendant %ds ]\n",res,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case RECULER :
                fprintf(pF,"[%s] [ COMMANDE URGENT : reculer avec une vitesse %d pendant %ds ]\n",res,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case TOURNER_DROITE :
                fprintf(pF,"[%s] [ COMMANDE URGENT : touner droite avec une vitesse %d pendant %ds ]\n",res,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case TOURNER_GAUCHE :
                fprintf(pF,"[%s] [ COMMANDE URGENT : tourner gauche avec une vitesse %d pendant %ds ]\n",t,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case ARRET_URGENCE :
                fprintf(pF,"[%s] [ COMMANDE URGENT : arret urgente ]\n",t);
                timespam(t,com.duree,res);
                strcpy(t,res);
            default:
                break;
        }
    }
    while (!is_empty(normale)){
        com = dequeue(normale,&status_normale);
        switch (com.type_mvt){
            case AVANCER :
                fprintf(pF,"[%s] COMMANDE NORMALE : avancer avec une vitesse %d pendant %ds\n",t,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case RECULER :
                fprintf(pF,"[%s] COMMANDE NORMALE : reculer avec une vitesse %d pendant %ds\n",t,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case TOURNER_DROITE :
                fprintf(pF,"[%s] COMMANDE NORMALE : touner droite avec une vitesse %d pendant %ds\n",t,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case TOURNER_GAUCHE :
                fprintf(pF,"[%s] COMMANDE NORMALE : tourner gauche avec une vitesse %d pendant %ds\n",t,com.vitesse,com.duree);
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            case OBSTACLE_PASSABLE :
                fprintf(pF,"[%s] OBSTACLE PASSABLE : passe avec une reduction de vitesse egale å %d pendant %ds\n",t,com.vitesse,com.duree);//notre tache
                timespam(t,com.duree,res);
                strcpy(t,res);
                break;
            default:
                break;
        }
    }
    return 0;
}

//TACHE 6 _______________________________*****________________________________
int longueure_du_piste(){
    int l;
    printf("donner le longueure du piste en pas");
    do
    {
        printf("donner un entier positive");
        scanf("%d",&l);
    } while (l<0);
    return l;
}
int obstacle_passble(){
    commande com = {AVANCER,NORMALE,1,10};
    enqueue(normale,com);
    return 0;

}
int passable(){
    return rand()%2;
}
//main :
int main(){
    normale=create_queue();
    urgente=create_queue();
    srand(time(NULL));
    int l = longueure_du_piste();
    printf("%d\n",capteure());
    do
    {
        if (capteure()){
            if(passable()){
                obstacle_passble();
                l--;
            }else{
                arret_urgente(&l);
            }
        }else{
        commande com;
        com=prendre_prochaine_commande();
        switch (com.priorite)
        {
            case NORMALE:
                ajouter_commande_normale(com);
                break;
            case URGENTE :
                ajouter_commande_urgente(com);
                break;
            default:
                break;
        }
        l--;
    }
    } while (l>0);
    Executer_suvgarde_Com();
    return 0;
}
