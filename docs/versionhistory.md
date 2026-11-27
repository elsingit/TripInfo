## Version history

This version history covers the design document. The document was first worked on between 2.10.2026 and 6.11.2026 (mid-term submission), and it continues to be updated during the final phase of the project. GitLab provides further information about everyone's contributions to the code.

**Table 1: Version history of the design document**

| Author | Version | Date | What |
|---|---|---|---|
| All | 0.1 | 2.10.2026 | Created initial design document |
| Salla Valio and Meri Välimäki | 0.2 | 12.10.2026 | Worked on 1, 2 & 3. Polishing document and adding additional information |
| All | 0.3 | 15.10.2026 | Reviewing document and finishing up document |
| All | 0.4 | 29.10.2026 | Improving design document by rewriting document skeleton |
| Salla Valio and Meri Välimäki | 1.1 | 1.11.2026 | Worked on chapters 1.1, 3, 4.1, 4.2 |
| Anni Laurila | 1.2 | 1.11.2026 | Added the use case diagram |
| Salla Valio and Meri Välimäki | 1.3 | 3.11.2026 | Worked on ch 3, 7, 8, 9 & 10 |
| Anni Laurila | 1.4 | 4.11.2026 | Worked on chapters 2.2, 5 and 10, minor fixes in others |
| Elsi Häkkinen | 1.5 | 5.11.2026 | Chapter 3 design patterns and their applications, clarified NFRs in chapter 2, worked on 1.1 and 5, minor fixes in other chapters |
| All | 1.6 | 5.11.2026 | Reviewing document and finishing document |
| Elsi Häkkinen | 1.7 | 6.11.2026 | Final review, fixing of figures |
| Salla Valio | 2.0 | 6.11.2026 | Finishing design document for mid-submission |
|All | 2.1 |19.11.2026 | Working on Final Design document |
|Salla and Meri Välimäki| 2.2 |23.11.2026 | Worked on 1 & 7, and fixed titles|
|All| 2.3 |26.11.2026 | Finalising document|



The table below shows how the responsibilities were divided on the implementation plan. Commit history shows actual changes, but these were the main responsibility areas for each team member.

**Table 2: Main development responsibilities of the team members**

| Author | Files implemented |
|---|---|
| Salla Valio and Meri Välimäki | CMakeLists |
| Salla Valio and Meri Välimäki | main.cpp |
| All | Main.qml |
| Anni Laurila | RoadWorks |
| Anni Laurila | RoadWorkAPI |
| Elsi Häkkinen | WeatherWarnings |
| Elsi Häkkinen | WeatherWarningAPI |
| Meri Välimäki | Tests |
| Salla Valio | RouteCheck |


The project work, including tasks outside of coding, was also split into 8 work packages shown in table 3 to make it easier to manage project workload and responsibilities.

**Table 3: Who does what**

| WP  | Description                                | Responsible            |
|-----|--------------------------------------------|------------------------|
| WP1 | Architecture, UML, documentation           | All                       |
| WP2 | Digitraffic client and parser              | Anni                   |
| WP3 | FMI client and parser                      | Elsi                   |
| WP4 | Map and UI skeleton                        | Salla and Meri         |
| WP5 | Feature toggles and map labels             | Anni, Elsi and Salla   |
| WP6 | Unit tests (Qt Test)                       | Meri                   |
| WP7 | Integration final report                   | All                    |
| WP8 | Bug fixing                                 | All                    |
| WP9 | Combining data from two APIs               | Salla and Meri         |

Each work package has a clear scope and defined deliverables before it can be considered done. This allows for tasks to be scheduled and worked simultaneously by different group members. The split allows the team to split workload more evenly and keep track of dependencies, spot risks early and track overall project progress against planned project timeline.