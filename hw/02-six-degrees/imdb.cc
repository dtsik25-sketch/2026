#include "imdb.h"

#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

const char* const IMDB::kActorFileName = "actordata";
const char* const IMDB::kMovieFileName = "moviedata";

IMDB::IMDB(const std::string& directory)
    : actorFile(nullptr),
      movieFile(nullptr),
      actorInfo{-1, 0, nullptr},
      movieInfo{-1, 0, nullptr} {
  actorFile = acquireFileMap(directory + "/" + kActorFileName, actorInfo);
  movieFile = acquireFileMap(directory + "/" + kMovieFileName, movieInfo);
}

IMDB::~IMDB() {
  releaseFileMap(actorInfo);
  releaseFileMap(movieInfo);
}

bool IMDB::good() const {
  return actorFile != nullptr && movieFile != nullptr;
}

const void* IMDB::acquireFileMap(const std::string& fileName, fileInfo& info) {
  info = {-1, 0, nullptr};
  info.fd = open(fileName.c_str(), O_RDONLY);
  if (info.fd == -1) {
    return nullptr;
  }

  struct stat stats {};
  if (fstat(info.fd, &stats) == -1 || stats.st_size <= 0) {
    close(info.fd);
    info.fd = -1;
    return nullptr;
  }

  info.fileSize = static_cast<std::size_t>(stats.st_size);
  void* mapping =
      mmap(nullptr, info.fileSize, PROT_READ, MAP_PRIVATE, info.fd, 0);
  if (mapping == MAP_FAILED) {
    close(info.fd);
    info = {-1, 0, nullptr};
    return nullptr;
  }

  info.fileMap = mapping;
  return info.fileMap;
}

void IMDB::releaseFileMap(fileInfo& info) {
  if (info.fileMap != nullptr) {
    munmap(const_cast<void*>(info.fileMap), info.fileSize);
  }
  if (info.fd != -1) {
    close(info.fd);
  }
  info = {-1, 0, nullptr};
}

bool IMDB::getCredits(const std::string& player,
                      std::vector<Film>& films) const {
  //Empty the films vector
  while(!films.empty()) {
    films.pop_back();
  }

  //Get how many actors are in the file
  const void *ptr = actorFile;
  int actorCount = 0;
  std::memcpy(&actorCount, ptr, sizeof(int));

  //For each actor
  for(int i = 1; i <= actorCount; i++) {

    //Get offset of the actor data
    int nameOffset = 0;
    std::memcpy(&nameOffset, (char*)ptr + i * sizeof(int), sizeof(int));

    //Read the name of the actor
    const char* readName = (char*)ptr + nameOffset;
    std::string name = "";
    while(*readName != '\0') {
      name += *readName;
      readName += 1;
    }

    //If we've found our actor, get their movie
    if(name == player) {
      //Read how many movies this actor has
      const short* movieCountPtr = (short*)((char*)ptr + nameOffset 
        + ((name.length() % 2 == 0) ? (name.length() + 2) : (name.length() + 1)));
      
      //Get the pointer to the first movie offset
      int bytesSoFar = (char*)movieCountPtr - (char*)ptr + 2;
      const int* movieOffsetPtr = (int*)((bytesSoFar % 4 == 0) ? (char*)ptr + bytesSoFar 
                                                : (char*)ptr + bytesSoFar + 2);
      
      for(int j = 0; j < *movieCountPtr; j++) {
          int movieOffset = *movieOffsetPtr;

          //Find the movie title and year
          const char *p = (char*)movieFile + movieOffset;
          std::string title = "";
          while(*p != '\0') {
              title += *p;
              p += 1;
          }
          p += 1;
          int year = *p + 1900;

          //Add the movie to the films vector
          films.push_back(Film{title, year});

          //Move to the next movie offset in the movieFile, keep in mind the last one
          if(j != *movieCountPtr - 1) {
            movieOffsetPtr += 1;
          }
      }

      return true;
    }
  }

  return false;
}

bool IMDB::getCast(const Film& movie,
                   std::vector<std::string>& players) const {
  //Empty the players vector
  while(!players.empty()) {
    players.pop_back();
  }

  //Get how many movies are in the file
  const void *ptr = movieFile;
  int movieCount = 0;
  std::memcpy(&movieCount, ptr, sizeof(int));

  //For each movie
  for(int i = 1; i <= movieCount; i++) {

    //Get offset of the movie data
    int movieOffset = 0;
    std::memcpy(&movieOffset, (char*)ptr + i * sizeof(int), sizeof(int));

    //Read the title and the year of the movie
    const char* read = (char*)ptr + movieOffset;
    std::string title = "";
    while(*read != '\0') {
      title += *read;
      read += 1;
    }
    read += 1;
    int year = *read;
    year += 1900;

    //If we've found our movie, get the cast
    if(Film{title, year} == movie) {
      //Read how many actors this movie has
      int bytesSoFar = (char*)read - (char*)ptr;
      const short* actorCountPtr = (short*)((char*)read + ((bytesSoFar % 2 == 0) ? 2 : 1));
      
      //Get the pointer to the first actor offset
      bytesSoFar = (char*)actorCountPtr - (char*)ptr + 2;
      const int* actorOffsetPtr = (int*)((char*)ptr + bytesSoFar + (bytesSoFar % 4 == 0 ? 0 : 2));
      
      for(int j = 0; j < *actorCountPtr; j++) {
          int actorOffset = *actorOffsetPtr;

          //Find the actor
          const char *p = (char*)actorFile + actorOffset;
          std::string name = "";
          while(*p != '\0') {
              name += *p;
              p += 1;
          }
          p += 1;

          //Add the name to the players vector
          players.push_back(name);

          //Move to the next actor offset in the actorFile, keep in mind the last one
          if(j != *actorCountPtr - 1) {
            actorOffsetPtr += 1;
          }
      }

      return true;
    }
  }

  return false;
}
