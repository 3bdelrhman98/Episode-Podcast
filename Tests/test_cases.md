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
| Single item | Summary, sort and BST with one episode | Works, height 1 | BST nodes 1, height 1 | Pass | T04 |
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

## 2. Console screenshots

Save them in `Screenshots/` with these names. Type each value and press Enter. The comma only separates the values. The steps continue in the same run until the session ends.

### Session A: start with no data file

Delete `Source_Code/episodes.txt`, then double-click `Source_Code/run.bat`.

| File name | Type | It shows | Category |
| --- | --- | --- | --- |
| 01_main_menu.png | nothing | The menu and the first-start message | Normal |
| 02_empty_state.png | 6, 9, 12, 14, 3, 1 | Safe messages on empty structures | Empty structure |
| 03_invalid_menu.png | abc, 99 | The program recovers from bad choices | Invalid data |
| 04_add_episode.png | 1, 3, 5, Intro to Stacks, 30 | Adding a record | Normal |
| 05_single_item.png | 7, 9, 1 | Summary and BST with one node | Boundary and single item |
| 06_duplicate_invalid_id.png | 1, 3, 5, then 1, 3, -5, then 13, 99 | Duplicate, negative and missing ID | Invalid data |
| 07_insert_positions.png | 1, 1, 3, Queues Explained, 45, then 1, 2, 8, Binary Trees 101, 25, 2, then 6 | List order 3, 8, 5 | Normal (linked list) |
| 08_update.png | 2, 5, 2, 40, then 4, 5 | Episode 5 now has 40 min | Normal |

Type 0 to leave.

### Session B: start with the sample data

In `Source_Code/`, copy `sample_episodes.txt` over `episodes.txt`, then run the program.

| File name | Type | It shows | Category |
| --- | --- | --- | --- |
| 09_load_and_display.png | 6 | 7 episodes loaded, playlist before the sort | Normal, file |
| 10_search.png | 4, 40, then 5, binary | BST search by ID and linear search by title | Algorithm |
| 11_bst_traversals.png | 9, 1, then 9, 2, then 9, 3 | Inorder, preorder, postorder, 7 nodes, height 3 | Algorithm (BST) |
| 12_sort_by_duration.png | 8 | Order 20, 30, 80, 50, 40, 70, 60 | Algorithm |
| 13_show_by_id.png | 17 | IDs 20 to 80 in order | Algorithm |
| 14_queue_fifo.png | 10, 30, then 10, 70, then 10, 40, then 15, 12, 12 | 30 plays first, then 70 | Integration (queue) |
| 15_status_before_remove.png | 13, 40, then 13, 50, then 13, 40, then 15 | 40 is playing, in Up Next and in History | Integration |
| 16_remove_everywhere.png | 3, 40, then 15, then 4, 40 | 40 is gone from all structures | Integration |
| 17_stack_back_lifo.png | 14, 14, 14, 14 | 50, 70, 30, then No previous episode. | Integration (stack) |
| 18_delete_bst_root.png | 3, 50, then 9, 2 | 60 becomes the root | Boundary (BST) |
| 19_save_and_exit.png | 0 | Saved 5 episode(s), Goodbye! | File |

### Single screenshots

| File name | How | It shows |
| --- | --- | --- |
| 20_damaged_file.png | Copy `Tests/inputs/damaged_episodes.txt` over `Source_Code/episodes.txt` and start the program | Warnings for lines 4 to 8, 3 episodes loaded |
| 21_history_full.png | Open `Tests/outputs/T08.txt` and capture the full message and the last status, or run `inputs/T08.txt` (502 plays is too many to type) | Full capacity of the fixed array |
| 22_all_tests.png | Run `Tests\run_all.ps1` | 26 of 26 scenarios |

## 3. Code screenshots

Section 6 of the report needs a few readable code screenshots. Each one needs a caption and a short explanation.

| File name | File and lines | What to explain |
| --- | --- | --- |
| code_01_structs.png | PodcastPlayer.h, `struct Episode` and `struct node` | The BST node points to the record and does not copy it |
| code_02_stack.png | PodcastPlayer_clean.cpp, 20 to 36 | Push on a full array, and pop |
| code_03_queue.png | PodcastPlayer_clean.cpp, 103 to 127 | enqueue and dequeue with front and rear |
| code_04_linked_list.png | PodcastPlayer_clean.cpp, 264 to 282 | Insert at a position |
| code_05_bst_delete.png | PodcastPlayer_clean.cpp, 569 to 597 | The delete cases and the successor |
| code_06_sort.png | PodcastPlayer_clean.cpp, 391 to 416 | The sort, and why the BST pointers are fixed |
| code_07_integration.png | PodcastPlayer_clean.cpp, 514 to 530 | One remove updates every structure |
