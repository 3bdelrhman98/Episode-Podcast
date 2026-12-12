#include <iostream>
#include <fstream>
#include <sstream>
#include "PodcastPlayer.h"
using namespace std;
node* root = NULL;
int curr_Id = -1;
node* find_node(node* root, int id);
int historyStack[MAX_HISTORY];
int top = -1;
bool s_isEmpty() {
    return top == -1;
}
bool s_isFull() {
    return top == MAX_HISTORY - 1;
}
int s_size() {
    return top + 1;
}
void s_push(int id) {
    if (s_isFull()) {
        cout << "History is full (" << MAX_HISTORY<< " episodes). Oldest entry removed.\n";
        for (int i = 0; i < top; i++)
            historyStack[i] = historyStack[i + 1];
        top--;
    }
    top++;
    historyStack[top] = id;
}
int s_pop() {
    if (s_isEmpty())
        return -1;
    int id = historyStack[top];
    top--;
    return id;
}
int s_peek() {
    if (s_isEmpty())
        return -1;
    return historyStack[top];
}
void s_display() {
    if (s_isEmpty()) {
        cout << "  (empty)\n";
        return;
    }
    for (int i = top; i >= 0; i--)
        cout << "  " << top - i + 1 << ". Episode ID " << historyStack[i] << "\n";
}
int s_removeId(int id) {
    int newTop = -1;
    for (int i = 0; i <= top; i++) {
        if (historyStack[i] != id) {
            newTop++;
            historyStack[newTop] = historyStack[i];
        }
    }
    int removed = top - newTop;
    top = newTop;
    return removed;
}
static void show_now_playing() {
    if (curr_Id == -1) {
        cout << "Now playing: nothing.\n";
        return;
    }
    Episode* ep = find_node(root, curr_Id)->e;
    cout << "Now playing: [" << ep->id << "] " << ep->title << " (" << ep->time << " min)\n";
}
static void play(int id) {
    if (id == curr_Id) {
        cout << "Episode " << id << " is already playing.\n";
        return;
    }
    if (curr_Id != -1)
        s_push(curr_Id);
    curr_Id = id;
    show_now_playing();
}
void play_byID() {
    int id = readint("Enter episode ID to play: ");
    if (find_node(root, id) == NULL) {
        cout << "Error: This Episode " << id << " not found.\n";
        return;
    }
    play(id);
}
void go_back() {
    if (s_isEmpty()) {
        cout << "No previous episode.\n";
        return;
    }
    curr_Id = s_pop();
    show_now_playing();
}
struct Q_Node {
    int data;
    Q_Node* next;
};
Q_Node* front = NULL;
Q_Node* rear = NULL;
int q_count = 0;
void enqueue(int id) {
    Q_Node* newNode = new Q_Node;
    newNode->data = id;
    newNode->next = NULL;
    if (rear == NULL) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    q_count++;
}
int dequeue() {
    if (front == NULL)
        return -1;
    Q_Node* temp = front;
    int id = temp->data;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    delete temp;
    q_count--;
    return id;
}
int q_peek() {
    if (front == NULL)
        return -1;
    return front->data;
}
int q_getrear() {
    if (rear == NULL)
        return -1;
    return rear->data;
}
bool q_isEmpty() {
    return front == NULL;
}
int q_size() {
    return q_count;
}
void q_display() {
    if (front == NULL) {
        cout << "  (empty)\n";
        return;
    }
    int position = 1;
    Q_Node* temp = front;
    while (temp != NULL) {
        cout << "  " << position << ". Episode ID " << temp->data << "\n";
        temp = temp->next;
        position++;
    }
}
int q_removeid(int id) {
    int removed = 0;
    Q_Node* temp = front;
    Q_Node* prev = NULL;
    while (temp != NULL) {
        if (temp->data == id) {
            Q_Node* toDelete = temp;
            if (prev == NULL)
                front = temp->next;
            else
                prev->next = temp->next;
            if (toDelete == rear)
                rear = prev;
            temp = temp->next;
            delete toDelete;
            q_count--;
            removed++;
        } else {
            prev = temp;
            temp = temp->next;
        }
    }
    return removed;
}
void clear() {
    while (dequeue() != -1) {}
}
void add_to_upnext() {
    int id = readint("Enter episode ID to add to Up Next: ");
    if (find_node(root, id) == NULL) {
        cout << "Error: Episode " << id << " not found.\n";
        return;
    }
    enqueue(id);
    cout << "Added to Up Next at position " << q_size() << ".\n";
}
void q_whole_playlist() {
    if (getHead() == NULL) {
        cout << "Playlist is empty. Nothing to queue.\n";
        return;
    }
    int added = 0;
    Episode* temp = getHead();
    while (temp != NULL) {
        enqueue(temp->id);
        added++;
        temp = temp->next;
    }
    cout << added << " episode(s) added to Up Next in playlist order.\n";
}
void play_next_ep() {
    if (q_isEmpty()) {
        cout << "Up Next is empty.\n";
        return;
    }
    play(dequeue());
}
void status() {
    show_now_playing();
    cout << "Up Next (Queue) - " << q_size() << " episode(s):\n";
    q_display();
    if (!q_isEmpty())
        cout << "  Next to play: " << q_peek() << " | Last in line: " << q_getrear() << "\n";
    cout << "History (Stack, top first) - " << s_size() << "/" << MAX_HISTORY << ":\n";
    s_display();
    if (!s_isEmpty())
        cout << "  Back will return to: " << s_peek() << "\n";
}
int readint(string prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(1000, '\n');
            return value;
        }
        if (cin.eof())
            return 0;
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}
string readtext(string prompt) {
    cout << prompt;
    string text;
    getline(cin, text);
    int start = 0;
    while (start < (int)text.length() && text[start] == ' ')
        start++;
    int end = (int)text.length() - 1;
    while (end >= start && (text[end] == ' ' || text[end] == '\r'))
        end--;
    return text.substr(start, end - start + 1);
}
Episode* head = NULL;
int countEpisodes = 0;
Episode* insert_at_beginning(int id, string title, int time) {
    Episode* newNode = new Episode;
    newNode->id = id;
    newNode->title = title;
    newNode->time = time;
    newNode->next = head;
    head = newNode;
    countEpisodes++;
    return newNode;
}
Episode* insert_at_middle(int position, int id, string title, int time) {
    if (position <= 1 || head == NULL) {
        return insert_at_beginning(id, title, time);
    }
    Episode* newNode = new Episode;
    newNode->id = id;
    newNode->title = title;
    newNode->time = time;
    Episode* temp = head;
    for (int i = 2; i < position; i++) {
        if (temp->next != NULL) {
            temp = temp->next;
        }
    }
    newNode->next = temp->next;
    temp->next = newNode;
    countEpisodes++;
    return newNode;
}
Episode* insert_at_end(int id, string title, int time) {
    Episode* newNode = new Episode;
    newNode->id = id;
    newNode->title = title;
    newNode->time = time;
    newNode->next = NULL;
    if (head == NULL) {
        head = newNode;
    }
    else {
        Episode* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    countEpisodes++;
    return newNode;
}
bool deleteEpisode(int id) {
    Episode* temp = head;
    Episode* prev = NULL;
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
        return false;
    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;
    delete temp;
    countEpisodes--;
    return true;
}
void displayList() {
    if (head == NULL) {
        cout << "Playlist is empty.\n";
        return;
    }
    cout << "Playlist contains " << countEpisodes << " episodes:\n";
    cout << "============================================\n";
    cout << "ID\tTitle\t\t\tTime\n";
    cout << "============================================\n";
    Episode* temp = head;
    while (temp != NULL) {
        cout << temp->id << "\t"
            << temp->title << "\t\t\t"
            << temp->time << " min\n";
        temp = temp->next;
    }
    cout << "============================================\n";
}
void traverseList() {
    if (head == NULL) {
        cout << "Playlist is empty.\n";
        return;
    }
    int totalMinutes = 0;
    Episode* longest = head;
    Episode* shortest = head;
    Episode* temp = head;
    while (temp != NULL) {
        totalMinutes += temp->time;
        if (temp->time > longest->time)
            longest = temp;
        if (temp->time < shortest->time)
            shortest = temp;
        temp = temp->next;
    }
    int hours = totalMinutes / 60;
    int minutes = totalMinutes - (hours * 60);
    cout << "\n======== Playlist Summary ========\n";
    cout << "Episodes            : " << countEpisodes << "\n";
    cout << "Total listening time: " << hours << " h " << minutes << " min\n";
    cout << "Longest  : " << longest->title << " (" << longest->time << " min)\n";
    cout << "Shortest : " << shortest->title << " (" << shortest->time << " min)\n";
}
string to_LowerText(string text) {
    for (int i = 0; i < (int)text.length(); i++)
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] + 32;
    return text;
}
Episode* search_by_id(int id) {
    Episode* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
int search_by_title(string keyword) {
    int found = 0;
    string key = to_LowerText(keyword);
    Episode* temp = head;
    while (temp != NULL) {
        if (to_LowerText(temp->title).find(key) != string::npos) {
            cout << "  [" << temp->id << "] " << temp->title
                << " (" << temp->time << " min)\n";
            found++;
        }
        temp = temp->next;
    }
    return found;
}
void sort_by_time() {
    if (head == NULL || head->next == NULL)
        return;
    Episode* current = head;
    Episode* index = NULL;
    while (current != NULL) {
        index = current->next;
        while (index != NULL) {
            if (current->time > index->time) {
                int tempId = current->id;
                current->id = index->id;
                index->id = tempId;
                string tempTitle = current->title;
                current->title = index->title;
                index->title = tempTitle;
                int tempTime = current->time;
                current->time = index->time;
                index->time = tempTime;
                find_node(root, current->id)->e = current;
                find_node(root, index->id)->e = index;
            }
            index = index->next;
        }
        current = current->next;
    }
}
int listSize() {
    return countEpisodes;
}
Episode* getHead() {
    return head;
}
void clearList() {
    while (head != NULL) {
        Episode* temp = head;
        head = head->next;
        delete temp;
    }
    countEpisodes = 0;
}
static bool is_valid_title(string title) {
    if (title.empty()) {
        cout << "Error: Title cannot be empty.\n";
        return false;
    }
    if (title.find('|') != string::npos) {
        cout << "Error: Title cannot contain the '|' character.\n";
        return false;
    }
    return true;
}
void add_episode() {
    cout << "Insert episode at:\n";
    cout << "1. Beginning\n";
    cout << "2. At a chosen position\n";
    cout << "3. End\n";
    int insertChoice = readint("Choose an option: ");
    if (insertChoice < 1 || insertChoice > 3) {
        cout << "Invalid Choice!\n";
        return;
    }
    int id = readint("Enter episode ID: ");
    if (id <= 0) {
        cout << "Error: ID must be a positive number.\n";
        return;
    }
    if (find_node(root, id) != NULL) {
        cout << "Error: An episode with ID " << id << " already exists.\n";
        return;
    }
    string title = readtext("Enter title: ");
    if (!is_valid_title(title))
        return;
    int duration = readint("Enter duration (minutes): ");
    if (duration <= 0) {
        cout << "Error: Duration must be a positive number.\n";
        return;
    }
    Episode* ep;
    if (insertChoice == 1) {
        ep = insert_at_beginning(id, title, duration);
    } else if (insertChoice == 2) {
        int position = readint("Enter position (starting at 1): ");
        if (position < 1) {
            cout << "Error: Position must be positive.\n";
            return;
        }
        ep = insert_at_middle(position, id, title, duration);
    } else {
        ep = insert_at_end(id, title, duration);
    }
    root = (root == NULL) ? new node(ep) : root->bst_insert(ep);
    cout << "Episode [" << id << "] added. Playlist now has " << listSize() << " episode(s).\n";
}
void update_episode() {
    int id = readint("Enter episode ID to update: ");
    node* found = find_node(root, id);
    if (found == NULL) {
        cout << "Error: Episode " << id << " not found.\n";
        return;
    }
    Episode* ep = found->e;
    cout << "Current: [" << ep->id << "] " << ep->title << " (" << ep->time << " min)\n";
    cout << "1. Change title\n2. Change duration\n";
    int choice = readint("Enter your choice: ");
    if (choice == 1) {
        string title = readtext("New title: ");
        if (!is_valid_title(title))
            return;
        ep->title = title;
    } else if (choice == 2) {
        int duration = readint("New duration (minutes): ");
        if (duration <= 0) {
            cout << "Error: Duration must be a positive number.\n";
            return;
        }
        ep->time = duration;
    } else {
        cout << "Invalid Choice!\n";
        return;
    }
    cout << "Episode [" << id << "] updated.\n";
}
void delete_episode() {
    int id = readint("Enter episode ID to remove: ");
    node* found = find_node(root, id);
    if (found == NULL) {
        cout << "Error: Episode " << id << " not found.\n";
        return;
    }
    string title = found->e->title;
    root = root->bst_delete(id);
    deleteEpisode(id);
    int fromQueue = q_removeid(id);
    int fromStack = s_removeId(id);
    if (curr_Id == id)
        curr_Id = -1;
    cout << "Removed \"" << title << "\" from the playlist and the index";
    cout << " (also " << fromQueue << " from Up Next, " << fromStack << " from History).\n";
}
void search_episodeTitle() {
    string keyword = readtext("Enter part of the title: ");
    if (keyword.empty()) {
        cout << "Error: Search keyword cannot be empty.\n";
        return;
    }
    int found = search_by_title(keyword);
    if (found == 0)
        cout << "No episodes match \"" << keyword << "\".\n";
    else
        cout << found << " match(es) found.\n";
}
    node* node::bst_insert(Episode* ep) {
        if (ep->id < key) 
            L = (L == NULL) ? new node(ep) : L->bst_insert(ep);
        else if (ep->id > key) 
            R = (R == NULL) ? new node(ep) : R->bst_insert(ep);
        return this;
    }
    node* node::bst_search(int id) {
        if (key == id)
            return this;
        node* child = (id < key) ? L : R;
        if (child == NULL)
            return NULL;
        return child->bst_search(id);
    }
    node* find_node(node* root, int id) {
        if (root == NULL)
            return NULL;
        return root->bst_search(id);
    }
    node* node::bst_smallest() {
        node* curr = this;
        while (curr->L != NULL)
            curr = curr->L;
        return curr;
    }
    node* node::bst_delete(int id) {
        if (id < key) {
            if (L != NULL)
                L = L->bst_delete(id);
        } else if (id > key) {
            if (R != NULL)
                R = R->bst_delete(id);
        } else {
            return bst_delete();
        }
        return this;
    }
    node* node::bst_delete() {
        if (L == NULL) {
            node* temp = R;
            delete this;
            return temp;
        }
        if (R == NULL) {
            node* temp = L;
            delete this;
            return temp;
        }
        node* succ = R->bst_smallest();
        key = succ->key;
        e = succ->e;
        R = R->bst_delete(key);
        return this;
    }
    void node::inOrder() {
        if (L != NULL) L->inOrder();
        cout << "  [" << key << "] " << e->title << "\n";
        if (R != NULL) R->inOrder();
    }
    void node::preOrder() {
        cout << "  [" << key << "] " << e->title << "\n";
        if (L != NULL) L->preOrder();
        if (R != NULL) R->preOrder();
    }
    void node::postOrder() {
        if (L != NULL) L->postOrder();
        if (R != NULL) R->postOrder();
        cout << "  [" << key << "] " << e->title << "\n";
    }
    int node::count_nodes() {
        int count = 1;
        if (L != NULL) count += L->count_nodes();
        if (R != NULL) count += R->count_nodes();
        return count;
    }
    int node::hight_bst() {
        int L_Height = (L == NULL) ? 0 : L->hight_bst();
        int R_Height = (R == NULL) ? 0 : R->hight_bst();
        return 1 + (L_Height > R_Height ? L_Height : R_Height);
    }
    void node::bst_clear() {
        if (L != NULL) L->bst_clear();
        if (R != NULL) R->bst_clear();
        delete this;
    }
    void search_episodeID() {
        int id = readint("Enter episode ID: ");
        node* found = find_node(root, id);
        if (found == NULL) {
            cout << "Episode " << id << " not found.\n";
            return;
        }
        Episode* ep = found->e;
        cout << "Found: [" << ep->id << "] " << ep->title << " (" << ep->time << " min)\n";
    }
    void display_episodes() {
        if (root == NULL) {
            cout << "Index is empty.\n";
            return;
        }
        cout << "BST nodes: " << root->count_nodes() << " | Playlist episodes: " << listSize()
            << " | Tree height: " << root->hight_bst() << "\n";
        cout << "1. Inorder (sorted by ID)\n2. Preorder\n3. Postorder\n";
        int choice = readint("Enter your choice: ");
        switch (choice) {
        case 1:
            root->inOrder();
            break;
        case 2:
            root->preOrder();
            break;
        case 3:
            root->postOrder();
            break;
        default:
            cout << "Invalid Choice!\n";
        }
    }
void sort_by_id() {
    if (root == NULL) {
        cout << "Index is empty.\n";
        return;
    }
    cout << "Episodes sorted by ID using BST:\n";
    root->inOrder();
}
int load_episodes(string fileName, node*& root) {
    ifstream inFile(fileName);
    if (!inFile) {
        cout << "No saved data found (" << fileName << "). Starting with an empty playlist.\n";
        return 0;
    }
    int loaded = 0;
    int lineNumber = 0;
    string line;
    while (getline(inFile, line)) {
        lineNumber++;
        if (!line.empty() && line[line.length() - 1] == '\r')
            line.erase(line.length() - 1);
        if (line.empty())
            continue;
        stringstream ss(line);
        int id, duration;
        char bar1, bar2;
        string title;
        if (!(ss >> id >> bar1 >> duration >> bar2) || bar1 != '|' || bar2 != '|') {
            cout << "Warning: line " << lineNumber << " is not valid, skipped.\n";
            continue;
        }
        getline(ss, title);
        if (id <= 0 || duration <= 0 || title.find_first_not_of(' ') == string::npos) {
            cout << "Warning: line " << lineNumber << " has invalid values, skipped.\n";
            continue;
        }
        if (find_node(root, id) != NULL) {
            cout << "Warning: line " << lineNumber << " repeats ID " << id << ", skipped.\n";
            continue;
        }
        Episode* ep = insert_at_end(id, title, duration);
        root = (root == NULL) ? new node(ep) : root->bst_insert(ep);
        loaded++;
    }
    inFile.close();
    return loaded;
}
int saveEpisodes(string fileName) {
    ofstream outFile(fileName);
    if (!outFile) {
        cout << "Error: could not open " << fileName << " for writing.\n";
        return -1;
    }
    Episode* temp = getHead();
    while (temp != NULL) {
        outFile << temp->id << '|' << temp->time << '|' << temp->title << '\n';
        temp = temp->next;
    }
    outFile.close();
    return listSize();
}
void load_data() {
    int count = load_episodes(DATA_FILE, root);
    if (count > 0)
        cout << "Loaded " << count << " episode(s) from " << DATA_FILE << ".\n";
}
void save_data() {
    int count = saveEpisodes(DATA_FILE);
    if (count >= 0)
        cout << "Saved " << count << " episode(s) to " << DATA_FILE << ".\n";
}
void cleanup() {
    if (root != NULL) root->bst_clear();
    root = NULL;
    clearList();
    clear();
}
int main() {
    int choice;
    cout << "===== Podcast Episode Player =====\n";
    load_data();
    do {
        cout << "\n----------- Main Menu -----------\n";
        cout << " 1. Add episode (choose location)\n";
        cout << " 2. Update episode\n";
        cout << " 3. Remove episode\n";
        cout << " 4. Search episode by ID\n";
        cout << " 5. Search episodes by title \n";
        cout << " 6. Display playlist\n";
        cout << " 7. Playlist summary\n";
        cout << " 8. Sort playlist by duration\n";
        cout << " 9. Show BST index \n";
        cout << "-- Playback (Queue + Stack) --\n";
        cout << "10. Add episode to Up Next\n";
        cout << "11. Queue the whole playlist\n";
        cout << "12. Play next\n";
        cout << "13. Play episode by ID\n";
        cout << "14. Back to previous episode\n";
        cout << "15. Player status\n";
        cout << "-- File --\n";
        cout << "16. Save now\n";
        cout << "-- Sort --\n";
        cout << "17. Show episodes sorted by ID (BST)\n";
        cout << " 0. Save and Exit\n";
        choice = readint("Enter your choice: ");
        switch (choice) {
        case 1: add_episode(); break;
        case 2: update_episode(); break;
        case 3: delete_episode(); break;
        case 4: search_episodeID(); break;
        case 5: search_episodeTitle(); break;
        case 6: displayList(); break;
        case 7: traverseList(); break;
        case 8:
            sort_by_time();
            cout << "Playlist sorted by duration (shortest first).\n";
            displayList();
            break;
        case 9: display_episodes(); break;
        case 10: add_to_upnext(); break;
        case 11: q_whole_playlist(); break;
        case 12: play_next_ep(); break;
        case 13: play_byID(); break;
        case 14: go_back(); break;
        case 15: status(); break;
        case 16: save_data(); break;
        case 17:
            sort_by_id();
            break;
        case 0:
            save_data();
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid Choice! Please try again.\n";
        }
    } while (choice != 0);
    cleanup();
    return 0;
}
