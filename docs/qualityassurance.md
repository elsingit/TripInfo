# Quality

Quality attributes of the system follow the ISO/IEC 25010 product quality model.

| Attribute | How the design supports it |
|---|---|
| Functional suitability | Results come from third-party sources (Digitraffic and FMI APIs). The two planned map layers, roadworks and weather warnings, are implemented and show the data from these APIs.|
| Performance efficiency | The Roadworks API supports over 60 requests per minute and the FMI download service allows 20 000 requests per day. Neither limit is a problem for the application. |
| Compatibility | Data is transferred between the frontend and the backend through Qt properties and signals (Q_PROPERTY). The API classes convert the Digitraffic JSON and FMI XML into internal Qt data structures, so the frontend does not depend on the external APIs' formats. |
| Interaction capability | The user has limited interaction possibilities (layer toggles and clicks) and cannot cause mistakes. |
| Reliability | FMI requests have a 15 second timeout and report failures through the fetchFailure signal. Roadworks request errors and invalid JSON are logged and result in an empty layer, so the application keeps running without that layer's data. Weather warnings are refreshed with a timer and expired warnings are removed (removeExpired). Recovery from network failures was not systematically tested. |
| Security | The user has no free input fields, so the user cannot cause major harm. |
| Maintainability | The system is modular and its components, such as the API services, are reusable. |
| Flexibility | The system is scalable: new features such as accidents are easy to add, but adding them is slow. Installation and configuration are described in the README. |
| Safety | The application only displays information and does not control anything, so safety risks are minimal. Safety was not specifically designed or tested.|