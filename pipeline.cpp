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

#include "pipeline.h"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#include <math.h>
#define ToRadian(x) (float)(((x) * M_PI / 180.0f))
#define ToDegree(x) (float)(((x) * 180.0f / M_PI))

mat4 InitCameraTransform(const vec3& Target, const vec3& Up)
{
    vec3 N = Target;
    N = glm::normalize(N);
    vec3 U = Up;
    U = glm::normalize(U);
    U = glm::cross(U,N);
    vec3 V = glm::cross(N,U);

    mat4 m;
    m[0][0] = U.x;   m[0][1] = U.y;   m[0][2] = U.z;   m[0][3] = 0.0f;
    m[1][0] = V.x;   m[1][1] = V.y;   m[1][2] = V.z;   m[1][3] = 0.0f;
    m[2][0] = N.x;   m[2][1] = N.y;   m[2][2] = N.z;   m[2][3] = 0.0f;
    m[3][0] = 0.0f;  m[3][1] = 0.0f;  m[3][2] = 0.0f;  m[3][3] = 1.0f;
    return m;
}

mat4 InitPersProjTransform(float FOV, float Width, float Height, float zNear, float zFar)
{
    const float ar         = Width / Height;
    const float zRange     = zNear - zFar;
    const float tanHalfFOV = tanf(ToRadian(FOV / 2.0f));

    mat4 m;
    m[0][0] = 1.0f/(tanHalfFOV * ar); m[1][0] = 0.0f;            m[2][0] = 0.0f;          m[3][0] = 0.0;
    m[0][1] = 0.0f;                   m[1][1] = 1.0f/tanHalfFOV; m[2][1] = 0.0f;          m[3][1] = 0.0;
    m[0][2] = 0.0f;                   m[1][2] = 0.0f;            m[2][2] = (-zNear -zFar)/zRange ; m[3][2] = 2.0f * zFar*zNear/zRange;
    m[0][3] = 0.0f;                   m[1][3] = 0.0f;            m[2][3] = 1.0f;          m[3][3] = 0.0;
    
    return m;
}

const mat4* Pipeline::GetTrans()
{
    mat4 ScaleTrans, RotateTrans, TranslationTrans, CameraTranslationTrans, CameraRotateTrans, PersProjTrans;

    ScaleTrans = glm::scale(glm::mat4(1.0f), m_scale);
    RotateTrans = glm::rotate(glm::mat4(1.0f), m_rotateInfo.z, vec3(0,0,1)) *
                    glm::rotate(glm::mat4(1.0f), m_rotateInfo.y, vec3(0,1,0)) *
                        glm::rotate(glm::mat4(1.0f), m_rotateInfo.x, vec3(1,0,0)); 
    TranslationTrans = glm::translate(glm::mat4(1.0f), m_worldPos);
    //CameraTranslationTrans = glm::translate(glm::mat4(1.0f), m_camera.Pos);
    //CameraRotateTrans = InitCameraTransform(m_camera.Target, m_camera.Up);
    mat4 view = glm::lookAt(m_camera.Pos, m_camera.Pos + m_camera.Target, m_camera.Up); //lookAt(glm::vec3(0.0, 2.0, 0.0), glm::vec3(0.0, 0.0, -4.0), glm::vec3(0.0, 1.0, 0.0));
    PersProjTrans = glm::perspective(m_persProj.FOV, 1.0f*m_persProj.Width/m_persProj.Height, m_persProj.zNear, m_persProj.zFar);
    //PersProjTrans = InitPersProjTransform(m_persProj.FOV, m_persProj.Width, m_persProj.Height, m_persProj.zNear, m_persProj.zFar);

    m_transformation = PersProjTrans * view * TranslationTrans * RotateTrans * model_trans * ScaleTrans;
    //m_transformation = PersProjTrans * CameraRotateTrans * CameraTranslationTrans * TranslationTrans * RotateTrans * ScaleTrans;
    return &m_transformation;
}

mat4 Pipeline::GetMVTrans()
{
    mat4 ScaleTrans, RotateTrans, TranslationTrans, CameraTranslationTrans, CameraRotateTrans, PersProjTrans;

    ScaleTrans = glm::scale(glm::mat4(1.0f), m_scale);
    RotateTrans = glm::rotate(glm::mat4(1.0f), m_rotateInfo.z, vec3(0,0,1)) *
                    glm::rotate(glm::mat4(1.0f), m_rotateInfo.y, vec3(0,1,0)) *
                        glm::rotate(glm::mat4(1.0f), m_rotateInfo.x, vec3(1,0,0)); 
    TranslationTrans = glm::translate(glm::mat4(1.0f), m_worldPos);
    //CameraTranslationTrans = glm::translate(glm::mat4(1.0f), m_camera.Pos);
    //CameraRotateTrans = InitCameraTransform(m_camera.Target, m_camera.Up);
    mat4 view = glm::lookAt(m_camera.Pos, m_camera.Pos + m_camera.Target, m_camera.Up); //lookAt(glm::vec3(0.0, 2.0, 0.0), glm::vec3(0.0, 0.0, -4.0), glm::vec3(0.0, 1.0, 0.0));

    mat4 MV_transformation = view * TranslationTrans * RotateTrans * model_trans * ScaleTrans;
    //m_transformation = PersProjTrans * CameraRotateTrans * CameraTranslationTrans * TranslationTrans * RotateTrans * ScaleTrans;
    return MV_transformation;
}
