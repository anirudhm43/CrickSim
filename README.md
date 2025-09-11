🏏 CrickSim

CrickSim – Cricket Match Simulation & Analysis in C

📌 Overview:

CrickSim is a Cricket Match Simulation & Analysis System written in C programming. It allows you to select teams from a predefined player file, simulate a 10-over cricket match, track player performance, and store results in an output file. The project combines data structures, file I/O, and randomization to provide a realistic cricket experience.

✨ Features:

Team Selection – Choose teams from Players.txt (with role, strike rate, economy, average).

Match Simulation – 10-over matches with random ball outcomes {0,1,2,3,4,6} and 20% wicket probability.

Strike Rotation – Automatically handled for odd runs.

Performance Tracking –

Batsmen: Runs, Balls, Strike Rate, Out/Not Out

Bowlers: Overs, Runs Conceded, Wickets, Economy Rate

Result Storage – Full summary saved to match_results.txt.

Ball-by-Ball Commentary – Console output with realistic match flow.

🛠️ Tech Stack:

Language: C

Concepts Used:

Structures & Enums

File Handling (I/O)

Pointers & Dynamic Memory

Randomization (rand())

Control Structures (Loops, if-else)

🚀 Installation & Setup:

Clone this repository:

git clone https://github.com/your-username/CrickSim.git
cd CrickSim


Compile the project:

gcc cricket_simulation.c -o cricket


Run the program:

./cricket


Download Players.txt (from this repository) and ensure it is placed in the same directory as the program.

This file contains all player details (name, role, batting strike rate, bowling economy, and average).

Without it, the program will not run correctly.

📊 Example Output:

Console Commentary:

=== Over 1 ===
Bowler: Jasprit Bumrah is bowling...
Ball 1: Virat Kohli scores 4 runs!
Ball 2: OUT! Virat Kohli is dismissed by Bumrah!
Ball 3: Shreyas Iyer scores 6 runs!


Stored in match_results.txt:

Match Summary:
Virat Kohli – Runs: 12, Balls: 4, SR: 300.00, Out
Shreyas Iyer – Runs: 18, Balls: 6, SR: 300.00, Not Out
Pat Cummins – Wickets: 2, Economy: 5.00

🔮 Future Enhancements:

Extend to T20 (20 overs) / ODI (50 overs) formats.

Implement toss & batting order choices.

Introduce player-specific probability models for realism.

Add graphical/statistical dashboards for match results.

🤝 Contributing

Contributions are welcome! Fork the repo, create a feature branch, and submit a pull request.

📜 License

This project is licensed under the MIT License – feel free to use and modify.

👤 Author – Anirudh M
