#include "competition.h"

#include <stddef.h>

typedef struct {
  Competition* comp;
  Robot* x;
  Robot* y;
} FightArgs;

void CompetitionInit(Competition* comp) {
  comp->isStopped = false;
  comp->numAliveRobots = 0;
  comp->numFreeRobots = 0;
  pthread_cond_init(&comp->cond, NULL);
  pthread_mutex_init(&comp->lock, NULL);

}

void *fight(void *args) {
  FightArgs fightArgs = (FightArgs*)args;

  bool result = RobotFightWith(fightArgs->x, fightArgs->y);
  pthread_mutex_lock(&fightArgs->comp->lock);
  Robot* winner = result ? fightArgs->x : fightArgs->y;
  fightArgs->comp->robots[fightsArgs->comp->numFreeRobots++] = winner;
  fightArgs->comp->numAliveRobots--;
  pthread_cond_signal(&fightArgs->comp->cond);
  pthread_mutex_unlock(&fightArgs->comp->lock);

  free(args);
  return NULL;
}

void *CompetitionManager(void *args) {
  Competition* comp = (Competition*)args;
  
  while(true) {
    pthread_mutex_lock(&comp->lock);
    while(comp->numFreeRobots < 2 && 
      !(comp->numAliveRobots < 2 && comp->isStopped)) {
        pthread_cond_wait(&comp->cond, &comp->lock);
    }

    if(comp->numAliveRobots < 2 && comp->isStopped) {
      pthread_mutex_unlock(&comp->lock);
      break;
    }

    pthread_t fightThread;
    FightArgs fightArgs = malloc(sizeof(FightArgs));
    fightArgs->comp = comp;
    fightArgs->x = comp->robots[--comp->numFreeRobots];
    fightArgs->y = comp->robots[--comp->numFreeRobots];
    pthread_mutex_unlock(&comp->lock);
    pthread_create(comp, NULL, fight, fightArgs);
    pthread_detach(&fightThread);
  }
  retrun NULL;
}

void CompetitionStart(Competition* comp) {
  pthread_create(&competitionThread, NULL, CompetitionManager, comp);
}

const Robot* CompetitionStop(Competition* comp) {
  Robot * result;
  pthread_mutex_lock(&comp->lock);
  comp->isStopped = true;
  pthread_mutex_unlock(&comp->lock);

  pthread_cond_signal(&comp->cond, &comp->lock);
  pthread_join(&competitionThread, NULL);

  pthread_mutex_destroy(&cond->lock);
  pthread_cond_destroy(&comp->cond);
  return comp->numAliveRobots == 1 ? comp->robots[0] : NULL;
}

bool CompetitionAddParticipant(Competition* comp, const Robot* robot) {
  pthread_mutex_lock(&comp->lock);
  if(!comp->isStopped) {
    comp->robots[comp->numFreeRobots++] = (Robot*)robot;
    comp->numAliveRobots++;
    pthread_mutex_unlock(&comp->lock);
    pthread_cond_signal(&comp->cond);
    return true;
  }
  pthread_mutex_unlock(&comp->lock);
  return false;
}
