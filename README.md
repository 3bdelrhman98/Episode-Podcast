# Podcast Episode Player

CS212 Data Structures project, idea 57.

This is a console program in C++ that works like a small podcast player. You keep a playlist of episodes, put some of them in an "Up Next" list, play them, and go back to the ones you already played. We wrote all four data structures by hand, so there is no std::stack, std::queue, std::list or std::map anywhere.

## What each data structure does

| Structure | Used for | Why we picked it |
| --- | --- | --- |
| Linked list | The playlist itself | Adding and removing episodes in the middle only changes two pointers |
| BST | Finding an episode by its ID | Average search is O(log n), and the inorder walk gives IDs in order |
| Queue | Up Next | First queued is first played, so it is FIFO |
| Stack | History for the Back button | The last episode played is the first one we go back to, so it is LIFO |

Every episode is stored only once, in the linked list. The BST keeps a pointer to it, and the queue and the stack keep just the ID. We did this so removing an episode can never leave a pointer to deleted memory.

## Folders

| Folder | What is inside |
| --- | --- |
| Source_Code/ | PodcastPlayer.h (structs and declarations), PodcastPlayer_clean.cpp (all the functions and main), run.bat, and sample_episodes.txt |
| Report/ | The project report (PDF) |
| Tests/ | test_cases.md, the input files, the saved outputs, and run_all.ps1 which runs every scenario |
| Screenshots/ | Console and code screenshots, named as listed in Tests/test_cases.md |

## How to build and run

On Windows, open Source_Code and double-click **run.bat**. It finds Visual Studio (or g++ if Visual Studio is not there), builds PodcastPlayer_clean.exe and starts it.

To build by hand, open **Developer PowerShell for VS** in the Source_Code folder:

```
cl /W3 /EHsc PodcastPlayer_clean.cpp
.\PodcastPlayer_clean.exe
```

With g++ (the code is plain C++11, but we did not test this build):

```
g++ -std=c++11 -Wall -Wextra -o PodcastPlayer_clean PodcastPlayer_clean.cpp
./PodcastPlayer_clean
```

We built and tested it with Visual Studio C++ (MSVC 14.51, /W3) and there were no warnings. If the build says LNK1104, the program is still open in another window, so close it first.

sample_episodes.txt holds 7 sample episodes. Copy it to episodes.txt in the same folder to start with them.

The program loads episodes.txt from the folder you start it in, and saves it again when you choose 16 or 0. Each line looks like this:

```
50|35|Introduction to Arrays
```

That is ID, then minutes, then title. Because of this a title can not contain the | character. Bad lines in the file are skipped and the program prints a warning for each one.

## Menu

| Option | Action |
| --- | --- |
| 1 | Add episode (at the beginning, at a position, or at the end) |
| 2 | Update title or duration |
| 3 | Remove episode |
| 4 | Search by ID |
| 5 | Search by title (part of the title is enough, capital letters do not matter) |
| 6 | Display playlist |
| 7 | Playlist summary (count, total time, longest, shortest) |
| 8 | Sort by duration |
| 9 | Show ID views (the BST inorder, preorder and postorder walks) |
| 10 | Add one episode to Up Next |
| 11 | Put the whole playlist in Up Next |
| 12 | Play next |
| 13 | Play an episode by ID |
| 14 | Back |
| 15 | Player status (now playing, Up Next, history) |
| 16 | Save now |
| 17 | Show episodes sorted by ID (BST inorder view, it does not change the playlist) |
| 0 | Save and exit |

When you remove an episode it is deleted from the BST, the list, the queue and the history, and if it was playing then nothing is playing anymore. After a sort the BST is fixed too, so searching by ID still gives the right episode.

## Testing

We ran 26 scenarios with scripted input. Each one has an input file in Tests/inputs and a saved output in Tests/outputs. The 28 test cases in section 7 of the report come from them. They also ran with AddressSanitizer and with a heap check, and there were no memory errors and no leaks. To run all of them, build the program first and then:

```
powershell -ExecutionPolicy Bypass -File Tests\run_all.ps1
```

The script uses a temporary folder, so it does not touch your episodes.txt. Tests/test_cases.md lists the tests and the screenshots.

## Known limits

- The BST is not balanced. If you add IDs in increasing order it becomes a chain, and the sort by duration gets very slow (we measured about 15 seconds for 1600 episodes in that case).
- The sort by duration is not stable, so two episodes with the same duration can swap places.
- The history keeps the last 500 episodes only, and there is no Forward button.
- The queue accepts the same episode more than once.
- Adding at the end of the list walks the whole list, because we have no tail pointer.

## Team

Misr University for Science and Technology (MUST), College of Information Technology. Practical section 7237, team 57. Aya Nasr Ahmed is the only member in a different section (CRN 7233).

| Name | University ID |
| --- | --- |
| Ahmed Hany Abdelkawy Abdelbadia | 200066673 |
| Aya Nasr Ahmed | 200071391 |
| Yahia Yasser Arafat Kamal | 200072023 |
| Kareem Hamdy Salman | 200077513 |
| Zeyad Alaa Kamel Mohamed | 200077517 |
| Abdelrahman Ahmed Hamed | 200086309 |

## Note about AI

We used an AI assistant (Claude by Anthropic) in this project. In the source code it was used to edit and correct the code, for example renaming functions, adapting the linked list and sorting code, and keeping the BST pointers correct after a sort. It was also used for this README, the report text and the test scripts, which were checked by running the program. We mention it here because the project rules ask us to.
