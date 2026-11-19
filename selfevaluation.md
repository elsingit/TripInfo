## Self-evaluation

### How well we stuck to the original design and implemented the planned features

Overall, we followed the original idea of a map application where the user toggles layers (road works, weather warnings) and the data comes from the Digitraffic and FMI APIs. The design document written for the mid-term submission was used as the skeleton of the project. It was improved with more detailed descriptions and diagrams, and the project was split into work packages with clear goals.

At the mid-term submission, the services that fetch data from the external APIs had been implemented but not yet integrated with the frontend, so no markers were shown on the map. The initial frontend view with the necessary components existed, but it was subject to change because no data was coming from the backend yet.

UPDATE: Describe the current state. Are all functional requirements implemented? Which features were implemented as planned and which were not?

### Changes made to the original design

At the mid-term submission we did not anticipate major changes. Showing a roadwork had been tested with simple data, and a weather warning was planned to be shown as an icon based on the warning type. We named three things that might still need changes:

- Better filtering of weather warnings: all warning types were shown, including ones less relevant to drivers, such as forest fire warnings.
- The detail screen for a single roadwork, which had not been tested.
- The pop-up for a weather warning, which had not been tested.

UPDATE: Say what actually changed and why. Did the filtering, detail screen and pop-up need changes? What else changed (for example the frontend-backend data transfer)?

### Individual tasks per group member

| Member | Tasks |
|---|---|
| Meri Välimäki | Mid-term: design document, GitLab work packages and the initial README (WP1), map and UI skeleton with layer switch buttons (WP4). UPDATE: add final-phase tasks |
| Salla Valio | Mid-term: design document, GitLab work packages and the initial README (WP1), map and UI skeleton with layer switch buttons (WP4). UPDATE: add final-phase tasks |
| Anni Laurila | Mid-term: studied the Roadworks API and made the initial API call (WP2). UPDATE: add final-phase tasks |
| Elsi Häkkinen | Mid-term: Weather warnings API, warnings fetched successfully (WP3). UPDATE: add final-phase tasks |

More detailed workload distribution is available in the [version history](docs/version-history.md).

The quality attribute analysis is in [quality.md](docs/quality.md).