The requirements below describe the functional and non-functional requirements that TripInfo must do and how well it must be able to do them. Each requirement has an ID so that it can be linked to the work package, a GitLab issue, and a test. We selected the most important ones to keep focus on a few solid features.

## Functional & Nonfunctional requirements

**Table 1: Program's functional requirements**

| Requirement | Description |
|-------------|-------------|
| FR1 | System displays an interactive map of Tampere. |
| FR2 | Weather warnings are shown. |
| FR3 | Roadworks icons are shown. |
| FR4 | The whole area affected by the roadwork is shown. |
| FR5 | Roadwork icons are clickable for more info. |
| FR6 | Weather warnings are clickable for more info. |
| FR7 | Update button activates fetching data again. |

These functional requirements cover the main idea of the application: one map where the user can check road conditions and choose which information to see.

**Table 2: Program's Nonfunctional requirements**

| Requirement | Description |
|-------------|-------------|
| NFR1 | If one or both APIs are not working, the program is still able to run and show some error message. |
| NFR2 | A new API should be able to be added without affecting the previous ones. |
| NFR3 | The application runs on desktop and Android. |
| NFR4 | The map stays responsive while panning and zooming. |

Nonfunctional requirements consider the reliability, scalability and usability of our application. These are the most important non-functional requirements we decided to prioritize.

Each requirement is linked back to a module in the UML diagrams, to a work package, and to GitLab issues, so the design and the implementation can be traced back to these requirements.

## Acceptance criteria

The acceptance criteria define when the product can be considered done.

- The user can look around on the map.
- The user can choose whether to see roadworks and weather warnings.
- The roadworks affecting the current area view are displayed on the map as icons.
- Roadwork icons are clickable for more information.
- The weather warnings are displayed as icons in the corner of the view.
- Weather warning icons are clickable for more information.
- An update button is clickable to get refreshed data.