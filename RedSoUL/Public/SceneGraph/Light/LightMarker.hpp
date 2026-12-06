/***************************************************************************************
                                                                                        
        *          .               *                              .               *     
        ███████╗██╗  ██╗██╗   ██╗        ██████╗  ██████╗  ██████╗         *            
        ██╔════╝██║ ██╔╝╚██╗ ██╔╝        ██╔══██╗██╔═══██╗██╔════╝                      
        ███████╗█████╔╝  ╚████╔╝         ██║  ██║██║   ██║██║  ███╗        .            
        ╚════██║██╔═██╗   ╚██╔╝          ██║  ██║██║   ██║██║   ██║                     
        ███████║██║  ██╗    ██║           ██████╔╝╚██████╔╝╚██████╔╝         *          
        ╚══════╝╚═╝  ╚═╝    ╚═╝           ╚═════╝  ╚═════╝  ╚═════╝                     
                                                                                        
        <~~~               .        SKY Dog Game                      ~~~>        *     
                                Real-Time | Cross-Platform           .                  
----------------------------------------------------------------------------------------
                                                                                        
                                  ,,                                                    
                  __           o-°°|\_____/)                                            
    Author:   (___()'`; Zee...  \_/|_)     )                                            
              /,    /`             \  __  /                                             
              \\"--\\              (_/ (_/                                              
    Created:  5/07/26  @  9:53 PM
    FileName: LightMarker.hpp @ RedSoUL Project
    History:
             - created by: 5/07/26: Zenggang LIU
                                                                                        
***************************************************************************************/


#pragma once


/// Library headers
#include "DataType/Float3D.hpp"
#include "SceneGraph/Light/LightType.hpp"
#include "SceneGraph/ObjectMarker.hpp"
#include "Text/StaticStringId.hpp"


class TransformMarker;


class LightMarker : public ObjectMarker
{
private:
    friend class SceneObject;


public:
    /// 获取光源类型
    LightType
    light_type () const;

    /// 检测光源是否产生阴影
    bool
    cast_shadow () const;

    float_3
    color () const;

    float
    intensity () const;

    void
    set_cast_shadow (
        const bool enabled);

    void
    set_color (
        const float_3 color);

    void
    set_intensity (
        const float intensity);


protected:
    typedef ObjectMarker SuperT;

    /// 抽象Marker类型信息
    DECLARE_MARKER_TYPE_INFO();

    LightMarker (
        SceneObject &         marker_owner,
        const StaticStringIdT marker_name_id,
        const LightType       light_type,
        const float_3         light_color,
        const float           light_intensity,
        const bool            does_cast_shadow);

    ~LightMarker ();

    LightMarker (
        const LightMarker &) = delete;
    LightMarker & operator = (
        const LightMarker &) = delete;

protected:
    /// 空间变换属性的参考
    TransformMarker & m_transform_marker;
    float_3           m_color;
    float             m_intensity;
    bool              m_cast_shadow;
    const LightType   m_light_type;
};
