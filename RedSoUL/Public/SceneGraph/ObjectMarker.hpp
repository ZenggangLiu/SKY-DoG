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
    Created:  16/05/26  @  6:50 PM
    FileName: ObjectMarker.hpp @ RedSoUL Project
    History:
             - created by: 16/05/26: Zenggang LIU
                                                                                        
***************************************************************************************/


#pragma once


/// Library headers
#include "SceneGraph/MarkerTypeInfo.hpp"
#include "Text/StaticStringId.hpp"


/// 物体属性基类
///
class ObjectMarker
{
private:
    friend class SceneObject;


protected:
    /// @param[in]  marker_name_id
    ///     Marker类型的名称。例如: TransformMarker
    ObjectMarker (
        SceneObject &         marker_owner,
        const StaticStringIdT marker_name_id);

    ~ObjectMarker ();

    ObjectMarker (
        const ObjectMarker &) = delete;
    ObjectMarker & operator = (
        const ObjectMarker &) = delete;

protected:
    /// Marker类型信息
    DECLARE_MARKER_TYPE_INFO();

    SceneObject &   m_marker_owner;
    StaticStringIdT m_marker_name_id;
};
