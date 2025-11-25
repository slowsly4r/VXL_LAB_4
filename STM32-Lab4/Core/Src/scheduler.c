/*
 * scheduler.c
 *
 *  Created on: Nov 26, 2025
 *      Author: GIGA
 */

/* scheduler.c */
#include "scheduler.h"

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t newTaskID = 0;

static sTask *head_task = 0;

static uint32_t Get_New_Task_ID(void) {
    newTaskID++;
    if (newTaskID == NO_TASK_ID) newTaskID++;
    return newTaskID;
}

static void List_Init(void) {
    head_task = 0;
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask = 0;
        SCH_tasks_G[i].next = 0;
    }
}

static void List_Insert_Sorted(sTask *newTask) {
    if (head_task == 0) {
        head_task = newTask;
        newTask->next = 0;
        return;
    }
    if (newTask->Delay < head_task->Delay) {
        head_task->Delay -= newTask->Delay;
        newTask->next = head_task;
        head_task = newTask;
        return;
    }
    sTask *curr = head_task;
    sTask *prev = 0;
    while (curr != 0) {
        if (newTask->Delay < curr->Delay) break;
        newTask->Delay -= curr->Delay;
        prev = curr;
        curr = curr->next;
    }
    if (prev != 0) {
        prev->next = newTask;
        newTask->next = curr;
        if (curr != 0) curr->Delay -= newTask->Delay;
    }
}

static void List_Pop_Head(void) {
    if (head_task != 0) head_task = head_task->next;
}

static uint8_t List_Remove_ById(uint32_t id) {
    if (head_task == 0) return 0;
    sTask *curr = head_task;
    sTask *prev = 0;
    while (curr != 0) {
        if (curr->TaskID == id) {
            if (curr->next != 0) curr->next->Delay += curr->Delay;
            if (prev == 0) head_task = curr->next;
            else prev->next = curr->next;
            curr->pTask = 0;
            curr->TaskID = 0;
            curr->next = 0;
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

void SCH_Init(void) {
    List_Init();
}

void SCH_Update(void) {
    if (head_task != 0) {
        if (head_task->Delay > 0) head_task->Delay--;
        if (head_task->Delay == 0) {
            head_task->RunMe += 1;
            if (head_task->Period) head_task->Delay = 0;
        }
    }
}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
    uint8_t idx = 0;
    while ((SCH_tasks_G[idx].pTask != 0) && (idx < SCH_MAX_TASKS)) {
        idx++;
    }
    if (idx == SCH_MAX_TASKS) return NO_TASK_ID;
    SCH_tasks_G[idx].pTask = pFunction;
    SCH_tasks_G[idx].Delay = DELAY;
    SCH_tasks_G[idx].Period = PERIOD;
    SCH_tasks_G[idx].RunMe = 0;
    SCH_tasks_G[idx].TaskID = Get_New_Task_ID();
    List_Insert_Sorted(&SCH_tasks_G[idx]);

    return SCH_tasks_G[idx].TaskID;
}

void SCH_Dispatch_Tasks(void) {
    if (head_task == 0) return;
    if (head_task->RunMe > 0) {
        (*head_task->pTask)();
        head_task->RunMe -= 1;
        sTask *temp = head_task;
        List_Pop_Head();
        if (temp->Period > 0) SCH_Add_Task(temp->pTask, temp->Period, temp->Period);
        temp->pTask = 0;
        temp->TaskID = 0;
        temp->next = 0;
    }
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    return List_Remove_ById(taskID);
}
