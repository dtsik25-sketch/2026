#include "six-degrees.h"

#include <queue>
#include <set>
#include <map>

using namespace std;

Path reconstruct(map<string, pair<Film, string>> path, string source, string target) {
  vector<pair<Film, string>> keepLinks;
  string current = target;

  while(current != source) {
    Film film = path.at(current).first;
    string prevActor = path.at(current).second;
    keepLinks.push_back({film, current});
    current = prevActor;
  }

  Path result(source);
  for(int i = (int)keepLinks.size() - 1; i >= 0; i--) {
    result.addConnection(keepLinks[i].first, keepLinks[i].second);
  }

  return result;
}

Path FindShortestPath(const IMDB& db, const string& source,
                      const string& target) {
  map<string, pair<Film, string>> pathSoFar;
  pathSoFar[source] = {};
  map<string, int> movieCount;
  movieCount[source] = 0;
  
  queue<string> pq;
  pq.push(source);

  set<string> visitedActors;
  visitedActors.insert(source);
  set<Film> visitedFilms;

  while(!pq.empty()) {
    string currActor = pq.front();
    pq.pop();

    if (movieCount[currActor] >= 6) continue;

    vector<Film> credits;
    db.getCredits(currActor, credits);

    for(int i = 0; i < (int)credits.size(); i++) {
      Film film = credits[i];
      if(visitedFilms.find(film) != visitedFilms.end()) continue;
      visitedFilms.insert(film);
      
      vector<string> cast;
      db.getCast(film, cast);
      for(int j = 0; j < (int)cast.size(); j++) {
        string actor = cast[j];

        if(visitedActors.find(actor) != visitedActors.end()) continue;
        visitedActors.insert(actor);

        pathSoFar[actor] = {film, currActor};
        movieCount[actor] = movieCount[currActor] + 1;
        pq.push(actor);

        if(actor == target) {
            return reconstruct(pathSoFar, source, target);
        }

      }

    }
  }
  
  return Path(source);
}
