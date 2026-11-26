## Self-evaluation

### How well we stuck to the original design and implemented the planned features

Overall, we followed the original idea of a map application where the user toggles layers (road works, weather warnings) and the data comes from the Digitraffic and FMI APIs. The design document written for the mid-term submission was used as the skeleton of the project. It was improved with more detailed descriptions and diagrams, and the project was split into work packages with clear goals.

At the mid-term submission, the services that fetch data from the external APIs had been implemented but not yet integrated with the frontend, so no markers were shown on the map. The initial frontend view with the necessary components existed, but it was subject to change because no data was coming from the backend yet.

All functional requirements were implemented successfully. Weather warnings were changed to be shown as text instead of icons. The original requirements described the MVP, but we ended up implementing also a route planner which rates the drivebility of the routes the user plans based on weather warnings and road works present on the route. Original architecture plan allowed us to implement the new function seamlessly.

### Changes made to the original design

We did not make major changes. Showing a roadwork had been tested with simple data, and a weather warning was planned to be shown as an icon based on the warning type. These are the main things we changed:

- Added the route check functionality, which combines the data from weather warnings and roadworks and rates the driving condition of route the user has picked on the map as either good, ok or bad.
- Better filtering of weather warnings and roadworks: the application showed also warnings that are not currently relevant, so we changed the UI to only show warnings that are currently relevant, so that the UI will not be cluttered. For the weather warnings there are also shown warning that will set on during the next 12 hours, as weather is more unpredictable. For future development a functionality could be implemented where user can also pick a point in near future (e.g. 25 hours from now) to check the warnings that are  relevant then.

### Individual tasks per group member

| Member | Tasks |
|---|---|
| Meri Välimäki | Mid-term: design document, GitLab work packages and the initial README (WP1), map and UI skeleton with layer switch buttons (WP4). Unit tests (WP6). Documentation (WP1). |
| Salla Valio | Design document, GitLab work packages and the initial README (WP1), map and UI skeleton with layer switch buttons (WP4). Routecheck implementation (WP9). Documentation (WP1).  |
| Anni Laurila | Studied the Roadworks API and made the initial API call (WP2). Roadworks connect to UI (WP7). Documentation (WP1). |
| Elsi Häkkinen | Weather warnings API, warnings fetched successfully (WP3). Weather warnings connect to UI, better filtering (WP7). Fixing the UI (WP8). Documentation (WP1). |

More detailed workload distribution is available in the [version history](docs/version-history.md).

The quality attribute analysis is in [quality.md](docs/quality.md).