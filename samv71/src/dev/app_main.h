/*
 * app_main.h
 *
 *  Created on: Aug 2, 2025
 *      Author: Admin
 */

#ifndef _APP_MAIN_H_
#define _APP_MAIN_H_

#include "stdio.h"
#include "os.h"
extern osThreadAttr_t laser_attr;

void vLaserTask(void *pvParameters);
void app_main(void);

#endif /* APP_APP_MAIN_H_ */
