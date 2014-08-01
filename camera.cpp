/*

	Copyright 2010 Etay Meiri

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/


#include <GL/freeglut.h>
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"

const static float StepScale = 0.25f;
const static float RotateStep = 0.25f;

Camera::Camera()
{
    m_pos    = vec3(0.0f, 0.0f, 0.0f);
    m_target = vec3(0.0f, 0.0f, 1.0f);
    m_up     = vec3(0.0f, 1.0f, 0.0f);
    
    Init();
}


Camera::Camera(const vec3& Pos, const vec3& Target, const vec3& Up)
{
    m_pos    = Pos;
    m_target = Target;
    m_target /= m_target.length();
    m_up     = Up;
    m_up /= m_up.length();
    
    Init();
}

void Camera::Init()
{
    glm::vec3 HTarget(m_target.x, 0.0, m_target.z);
    HTarget = glm::normalize(HTarget);
    
    if (HTarget.z >= 0.0f)
    {
        if (HTarget.x >= 0.0f)
        {
            m_AngleH = 360.0f - ToDegree(asin(HTarget.z));
        }
        else
        {
            m_AngleH = 180.0f + ToDegree(asin(HTarget.z));
        }
    }
    else
    {
        if (HTarget.x >= 0.0f)
        {
            m_AngleH = ToDegree(asin(-HTarget.z));
        }
        else
        {
            m_AngleH = 90.0f + ToDegree(asin(-HTarget.z));
        }
    }
    
    m_AngleV = -ToDegree(asin(m_target.y));

    //std::cout << "m_AngleV:" << m_AngleV << std::endl;
    //std::cout << "m_AngleH:" << m_AngleH << std::endl;
}

bool Camera::OnKeyboard(int Key)
{
    bool Ret = false;

    switch (Key) {

    case GLUT_KEY_UP:
        {
            m_pos += (m_target * StepScale);
            Ret = true;
        }
        break;

    case GLUT_KEY_DOWN:
        {
            m_pos -= (m_target * StepScale);
            Ret = true;
        }
        break;

    case GLUT_KEY_LEFT:
        {
            vec3 Left = glm::cross(m_up, m_target);
            Left = glm::normalize(Left);
            Left *= StepScale;
            m_pos += Left;
            Ret = true;
        }
        break;

    case GLUT_KEY_RIGHT:
        {
            vec3 Right = glm::cross(m_target,m_up);
            Right = glm::normalize(Right);
            Right *= StepScale;
            m_pos += Right;
            Ret = true;
        }
        break;
        
    case GLUT_KEY_PAGE_UP:
        {
            m_pos += (m_up * StepScale);
            Ret = true;
        }
        break;
    
    case GLUT_KEY_PAGE_DOWN:
        {
            m_pos -= (m_up * StepScale);
            Ret = true;
        }
        break;
        
    case GLUT_KEY_F5:
        {
            m_AngleH += RotateStep;
            Update();
        }
        break;
        
    case GLUT_KEY_F6:
        {
            m_AngleH -= RotateStep;
            Update();
        }
        break;       

    case GLUT_KEY_F7:
        {
            m_AngleV += RotateStep;
            Update();
        }
        break;
        
    case GLUT_KEY_F8:
        {
            m_AngleV -= RotateStep;
            Update();
        }
        break;   
    }

    //std::cout << "camera position: " << m_pos.x << " " << m_pos.y << " " << m_pos.z << std::endl;
    return Ret;
}


void Camera::Update()
{
    const glm::vec3 Vaxis(0.0f, 1.0f, 0.0f);

    // Rotate the view vector by the horizontal angle around the vertical axis
    glm::vec3 View(1.0f, 0.0f, 0.0f);
    glm::vec4 tmpView;
    glm::mat4 rot = glm::rotate(glm::mat4(1.0f), m_AngleH, Vaxis);
    tmpView.x = View.x; tmpView.y = View.y; tmpView.z = View.z;
    tmpView = rot * tmpView;
    View.x = tmpView.x; View.y = tmpView.y; View.z = tmpView.z;
    //View.Rotate(m_AngleH, Vaxis);
    View = glm::normalize(View);

    // Rotate the view vector by the vertical angle around the horizontal axis
    glm::vec3 Haxis = glm::cross(Vaxis, View);
    Haxis = glm::normalize(Haxis);
    rot = glm::rotate(glm::mat4(1.0f), m_AngleV, Haxis);
    tmpView.x = View.x; tmpView.y = View.y; tmpView.z = View.z;
    tmpView = rot * tmpView;
    View.x = tmpView.x; View.y = tmpView.y; View.z = tmpView.z;
    //View.Rotate(m_AngleV, Haxis);
       
    m_target = View;
    m_target = glm::normalize(m_target);

    m_up = glm::cross(m_target, Haxis);
    m_up = glm::normalize(m_up);
}
