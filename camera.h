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

#ifndef CAMERA_H
#define	CAMERA_H

#include <glm/glm.hpp>

#define ToRadian(x) (float)(((x) * M_PI / 180.0f))
#define ToDegree(x) (float)(((x) * 180.0f / M_PI))

using namespace glm;

class Camera
{
public:

    Camera();

    Camera(const vec3& Pos, const vec3& Target, const vec3& Up);

    bool OnKeyboard(int Key);

    const vec3& GetPos() const
    {
        return m_pos;
    }

    const vec3& GetTarget() const
    {
        return m_target;
    }

    const vec3& GetUp() const
    {
        return m_up;
    }

private:
    
    void Update();
    void Init();
    
    float m_AngleH;
    float m_AngleV;
    vec3 m_pos;
    vec3 m_target;
    vec3 m_up;
};

#endif	/* CAMERA_H */

