#ifndef PodcastPlayer
#define PodcastPlayer
#include <iostream>
#include <string>
using namespace std;

struct Episode {
    int id;
    string title;
    int time;
    Episode* next;
};

const int MAX_HISTORY = 500;
void s_push(int id);
int s_pop();
int s_peek();
bool s_isEmpty();
bool s_isFull();
int s_size();
void s_display();
int s_removeId(int id);
void play_byID();
void go_back();

void enqueue(int id);
int dequeue();
int q_peek();
int q_size();
int q_getrear();
int q_removeid(int id);
bool q_isEmpty();
void q_display();
void clear();
void add_to_upnext();
void q_whole_playlist();
void play_next_ep();
void status();

int readint(string prompt);
string readtext(string prompt);

Episode* insert_at_beginning(int id, string title, int time);
Episode* insert_at_middle(int position, int id, string title, int time);
Episode* insert_at_end(int id, string title, int time);
bool deleteEpisode(int id);
void displayList();
void traverseList();
Episode* search_by_id(int id);
int search_by_title(string keyword);
string to_LowerText(string text);
void sort_by_time();
int listSize();
Episode* getHead();
void clearList();

void add_episode();
void update_episode();
void delete_episode();
void search_episodeTitle();

struct node{
    int key;
    Episode* e;
    node* L;
    node* R;
    node(Episode* ep){
        key = ep->id;
        e = ep;
        L = NULL;
        R = NULL;
    }
    node* bst_insert(Episode* ep);
    node* bst_search(int id);
    node* bst_delete(int id);
    node* bst_smallest();
    node* bst_delete();
    void inOrder();
    void preOrder();
    void postOrder();
    int count_nodes();
    int hight_bst();
    void bst_clear();
};

void search_episodeID();
void display_episodes();
void sort_by_id();

const string DATA_FILE = "episodes.txt";
int load_episodes(string fileName, node*& root);
int saveEpisodes(string fileName);
void load_data();
void save_data();

void cleanup();

#endif
