#include "six-degrees.h"

#include <queue>
#include <set>
#include <map>

using namespace std;

Path FindShortestPath(const IMDB& db, const string& source,
                      const string& target) {
  map<string, vector<paitr<Film, string>>> pathSoFar;
  pathSoFar[source] = {};
  
  queue<string> pq;
  pq.push(source);

  set<string> visitedActors;
  set<Film> visitedFilms;

  while(!pq.empty()) {
    string currActor = pq.front();
    pq.pop();

    vector<Film> credits;
    db.getCredits(currActor, credits);

    for(int i = 0; i < (int)credits.size(); i++) {
      int film = credits[i];
      if(visitedFilms.find(film) != film.end()) continue;
      

    }
  }
  
}
