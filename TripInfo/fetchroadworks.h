#ifndef FETCHROADWORKS_H
#define FETCHROADWORKS_H
#include <string>
#include <map>

class fetchRoadWorks
{
public:
    fetchRoadWorks();
    std::string url = "https://tie.digitraffic.fi/api/traffic-message/v2/roadworks";
    std::map<std::string, std::string> headers = {"Digitraffic-User","TripInfo"};
};

#endif // FETCHROADWORKS_H
