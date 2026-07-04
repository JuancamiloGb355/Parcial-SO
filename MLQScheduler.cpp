#include "MLQScheduler.hpp"
#include <algorithm>
/*

Declaración de métodos para la clase del planificador: verificaciones a nivel de cola, entre niveles y de prioridad entre
procesos, así como expropiatividad



*/

MLQScheduler::MLQScheduler(std::vector<std::unique_ptr<SchedulingQueue>> queues,
                            std::vector<std::shared_ptr<Process>> allProcesses)
    : queues_(std::move(queues)) {
    
    std::sort(queues_.begin(), queues_.end(),
              [](const auto& a, const auto& b) { return a->level < b->level; });
    for (auto& q : queues_) {
        queueByLevel_[q->level] = q.get();
    }
    pending_ = std::move(allProcesses);
    std::sort(pending_.begin(), pending_.end(),
              [](const auto& a, const auto& b) { return a->at < b->at; });
}

void MLQScheduler::releaseArrivals() {
    while (!pending_.empty() && pending_.front()->at <= time_) {
        auto p = pending_.front();
        pending_.erase(pending_.begin());
        queueByLevel_[p->queueLevel]->add(p);
    }
}

SchedulingQueue* MLQScheduler::highestPriorityNonEmpty() {
    for (auto& q : queues_) {
        if (!q->isEmpty()) return q.get();
    }
    return nullptr;
}

void MLQScheduler::maybePreempt() {
    if (!current_) return;
    for (auto& q : queues_) {
        if (q.get() == currentQueue_) break;  // el nivel del actual
        if (!q->isEmpty()) {
            currentQueue_->requeue(current_);
            current_ = nullptr;
            currentQueue_ = nullptr;
            ticksRun_ = 0;
            return;
        }
    }
}

void MLQScheduler::pickNextIfNeeded() {
    if (current_) return;
    SchedulingQueue* q = highestPriorityNonEmpty();
    if (!q) return;
    current_ = q->popNext();
    currentQueue_ = q;
    ticksRun_ = 0;
    if (current_->startedAt == -1) {
        current_->startedAt = time_;
    }
}

void MLQScheduler::maybePreemptWithinLevel() {
    
    if (!current_) return;
    if (!currentQueue_->isPreemptive()) return;
    if (currentQueue_->isEmpty()) return;

    auto it = std::min_element(
        currentQueue_->items.begin(), currentQueue_->items.end(),
        [](const auto& a, const auto& b) { return a->remaining < b->remaining; }
    );
    if ((*it)->remaining < current_->remaining) {
        currentQueue_->requeue(current_);
        current_ = nullptr;
        currentQueue_ = nullptr;
        ticksRun_ = 0;
    }
}

// Función que ejecuta el algoritmo de multinivel de acuerdo a las colas definidas

std::vector<std::shared_ptr<Process>> MLQScheduler::run() {
    auto anyQueueNonEmpty = [this]() {
        return std::any_of(queues_.begin(), queues_.end(),
                            [](const auto& q) { return !q->isEmpty(); });
    };

    while (!pending_.empty() || current_ || anyQueueNonEmpty()) {
        releaseArrivals();
        maybePreempt();
        maybePreemptWithinLevel();
        pickNextIfNeeded();

        if (!current_) {
            
            if (!pending_.empty()) {
                time_ = std::max(time_, pending_.front()->at);
            }
            continue;
        }

     
        current_->remaining -= 1;
        ticksRun_ += 1;
        time_ += 1;

        if (current_->remaining == 0) {
            current_->finishedAt = time_;
            finished_.push_back(current_);
            current_ = nullptr;
            currentQueue_ = nullptr;
            ticksRun_ = 0;
            continue;
        }

        
        if (currentQueue_->hasQuantum() && ticksRun_ >= currentQueue_->quantum()) {
            currentQueue_->requeue(current_);
            current_ = nullptr;
            currentQueue_ = nullptr;
            ticksRun_ = 0;
        }
    }

    return finished_;
}
