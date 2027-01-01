# TripInfo
# COMP.SE.110 — Group assignment repository

This repository contains group Gangaroos group assignment for course COMP.SE.110 Software design. The project in question is TripInfo, an application for seeing roadworks and weather warnings before going on a drive.

## Contributing to the program
- Install QtCreator with student license from https://www.qt.io/development/qt-educational-license#application Make sure that the version installed is Qt6.12. 
- Choose development tools and then desktop tools. 
- Choose to customize installation. 
- Find and install QtPositioning and QtLocation with Qt version 6.12. 
- Finish installation. 
- Get code from Git with git clone with [SSH key](https://plus.tuni.fi/graderC/static/compcs110-s2021/rounds/rn1/05__ssh_fi.html) by using command "git clone git@course-gitlab.tuni.fi:compse110-fall2026/gangaroos.git". 
- Create a branch to do your implementation. Also, mark which work package you are working on on GitLab. 
- After feature is done, fetch from main and make sure that there are no conflicts or solve them. 
- Lint code in QtCreator by choosing Analyze -> Clang-Tidy and Analyze -> Clazy
- Create a merge request and assign another team member to review the request.

## Using the application
This application can be run by downloading the zip named version_x.x. After unzipping the folder, navigate to version_x.x and open file appTripInfo.exe and the application should run automatically without need to download anything. The current release is version_3.0

## Technologies
C++, Qt(Qt Location, QT Positioning, QT Test), CMake, GitLab

## Data sources

- Digitraffic road traffic messages (roadworks): https://tie.digitraffic.fi/api/traffic-message/v2/roadworks
  Requests include a Digitraffic-User header. Digitraffic recommends it, and requests without it may be throttled.
- FMI weather warnings (CAP feed): https://alerts.fmi.fi/cap/feed/atom_en-GB.xml
  Contains warnings in effect for the next 0-5 days. Data is © Finnish Meteorological Institute, licensed under Creative Commons BY 4.0.

## Documentation
Requirements, quality assurance and testing guide can be found in the docs/ folder.

## Team
Anni, Elsi, Meri, Salla
