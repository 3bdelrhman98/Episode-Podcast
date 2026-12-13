# Test cases and screenshots

Program under test: `PodcastPlayer_clean.cpp` with `PodcastPlayer.h`.

## 1. Test summary

Every row was run and the real output matched the expected output. The input of each run is in `inputs/` and the full output is in `outputs/`. The list of 28 test cases is in section 7 of the report.

| Category | Input | Expected | Actual | Result | Run |
| --- | --- | --- | --- | --- | --- |
| Normal | Add 5, 3 and 8, then display | Three rows in the order added | 5, 3, 8 | Pass | T01 |
| Normal | Search ID 3 | Episode 3 is found | Found: [3] Queues Explained (45 min) | Pass | T01 |
| Normal | Update the duration of ID 5 to 40 | New value in the table | 40 min | Pass | T01 |
| Normal | Insert at the beginning, position 2, position 10 and position 1 | The list follows the positions | 40, 30, 70, 50, 20 | Pass | T12 |
| Empty | Display, search, remove, play next and Back with no data | Safe messages | Playlist is empty. Episode 1 not found. Up Next is empty. No previous episode. | Pass | T02 |
| Single item | Summary, sort and BST with one episode | Works, height 1 | Saved IDs 1, levels 1 | Pass | T04 |
| Boundary | Remove the last episode, then the first | The list is correct at both ends | 6 rows, then 5 rows starting at 30 | Pass | T11 |
| Boundary | 502 plays with a history of 500 | Full message, oldest entry dropped | History is full (500 episodes). History 500/500 | Pass | T08 |
| Boundary | Remove a leaf, a node with one child, and the root | BST stays correct | Preorder 60, 40, 70, 80 at the end | Pass | T09 |
| Invalid | `abc`, then `99`, in the main menu | Message, then the menu again | Invalid input! Invalid Choice! | Pass | T03 |
| Invalid | Add ID 5 twice | Refused | An episode with ID 5 already exists. | Pass | T03 |
| Invalid | ID -5, empty title, title with a bar, duration 0 | Refused | One clear error for each | Pass | T03 |
| Invalid | Remove, play and queue ID 99 | Not found | Episode 99 not found. | Pass | T03 |
| Integration | Queue 30, 70, 20, then Play next twice | FIFO | Plays 30, then 70 | Pass | T05a |
| Integration | Play more episodes, then Back | LIFO | 70, then 30, then No previous episode. | Pass | T05a |
| Integration | Remove 40 while it is playing, queued twice and in the history | Gone from every structure | also 2 from Up Next, 1 from History | Pass | T05b |
| File | Save, exit and start again | Same playlist | Loaded 3 episode(s) | Pass | T07a, T07b |
| File | Start with a damaged file | Bad lines skipped | Warnings for lines 4 to 8, 3 episodes loaded | Pass | T07c |
| Algorithm | Sort 7 episodes by duration | Shortest first | 20, 30, 80, 50, 40, 70, 60 | Pass | T06 |
| Algorithm | Search for `BINARY` in the titles | Capital letters do not matter | 2 match(es) found. | Pass | T06 |

To repeat all 26 runs, build with `Source_Code\run.bat`, then from the project folder:

```
powershell -ExecutionPolicy Bypass -File Tests\run_all.ps1
```

## 2. Screenshots

All images are in `Screenshots/`, and the report shows them as Figures 1 to 28 with captions.

### Screenshots of a live run (01 to 39), normal operation

Files 08, 13 and 21 (.png) are program output drawn as images, made after the table columns were aligned. The others are screen captures (.jpeg).

| Files | What they show |
| --- | --- |
| 01 to 02 | Main menu and the add menu |
| 03 to 08 | Adding at the beginning, at the end and at a chosen position, then the playlist |
| 09 to 13 | Updating the duration and the title, then the playlist |
| 14 to 15 | Removing an episode |
| 16 to 20 | Search by ID and by title, and choosing the summary |
| 21 | Sort by duration |
| 22 to 25 | The three BST views (inorder, preorder, postorder) |
| 26 to 32 | Adding to Up Next, one episode and the whole playlist |
| 33 to 36 | Play next, play by ID and Back |
| 37 | Player status |
| 38 to 39 | Save now, and episodes in ID order |

### Captured program output (.png)

These are not screen captures. They are the output of the scripted test runs in `outputs/`, drawn as images.

| File | Tests | Category |
| --- | --- | --- |
| output_01_empty_structures.png | E1 to E3 | Empty structure |
| output_02_invalid_input.png | I1 to I6 | Invalid data |
| output_03_remove_everywhere.png | G3 | Integration |
| output_04_history_full.png | B4 | Full capacity of the fixed array |
| output_05_damaged_file.png | F2 | File handling |
| output_06_all_tests.png | all 26 scenarios | Test run |
| output_07_single_item.png | B1 | Single item |

## 3. Code images

| File | What it shows |
| --- | --- |
| code_01_structs.png | `struct Episode` and `struct node` |
| code_02_stack.png | Push on a full history stack |
| code_03_queue.png | enqueue and dequeue with front and rear |
| code_04_linked_list.png | Insert at a position |
| code_05_bst_delete.png | The BST delete cases and the successor |
| code_06_sort.png | The duration sort, and fixing the BST pointers |
| code_07_integration.png | One remove updates every structure |
