# Quality

Quality attributes of the system follow the ISO/IEC 25010 product quality model.

| Attribute | How the design supports it |
|---|---|
| Functional suitability | Results come from third-party sources (Digitraffic and FMI APIs). All planned features are implemented. TODO: update status |
| Performance efficiency | The Roadworks API supports over 60 requests per minute and the FMI download service allows 20 000 requests per day. Neither limit is a problem for the application. |
| Compatibility | Data is transferred between the frontend and the backend. TODO: describe how this works now |
| Interaction capability | The user has limited interaction possibilities (layer toggles and clicks) and cannot cause mistakes. |
| Reliability | TODO: describe how fault tolerance and recoverability were handled, or that they were not tested |
| Security | The user has no free input fields, so the user cannot cause major harm. |
| Maintainability | The system is modular and its components, such as the API services, are reusable. |
| Flexibility | The system is scalable: new features such as accidents are easy to add, but adding them is slow. Installation and configuration are described in the README. |
| Safety | TODO: describe testing, or state that safety was not designed or tested |