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
    Created:  13/05/26  @  10:05 PM
    FileName: RenderScene.hpp @ RedSoUL Project
    History:
             - created by: 13/05/26: Zenggang LIU
             - renamed by: 01/12/26: Zenggang LIU
               from GameScene.hpp to RenderScene.hpp
                                                                                        
***************************************************************************************/


#pragma once


/// System headers
#include <vector>


class SceneObject;


/// 游戏场景
class RenderScene
{
public:
    typedef std::vector<SceneObject *> SceneObjectListT;

public:

    /// 获取活跃的场景实例
    /// NOTE: 只有一个场景活跃
    ///
    /// @return
    ///     RenderScene的实例, 如果有活跃场景
    ///     nullptr,          如果无活跃场景
    static
    RenderScene *
    active_scene ();

    /// 创建一个空场景实例
    ///
    /// @return
    ///     空场景的指针, 如果创建成功
    ///     nullptr,     如果创建失败(NOTE: 此时原有的活跃场景实例依旧有效)
    static
    RenderScene *
    create_empty_scene ();

    /// 创建SceneObject
    ///
    /// @param[in]  father
    ///     父节点(nullptr, 如果无)
    SceneObject *
    create_object (
        SceneObject * const father);

    /// 销毁SceneObject
    void
    destroy_object (
        SceneObject *& scene_object);

    /// 设置主照相机(用来在窗口中渲染的照相机)
    void
    set_main_camera (
        SceneObject & camera_object);

    void
    render ();


private:
    friend class CameraMarker;
    friend class GeometryData;
    friend class LightMarker;
    friend class TransformMarker;

     RenderScene ();

    ~RenderScene ();

    RenderScene (
        const RenderScene &) = delete;
    RenderScene & operator = (
        const RenderScene &) = delete;

    /// 注册照相机(由CameraMarker独家使用)
    void
    register_camera (
        SceneObject & camera_object);

    /// 注销照相机(由CameraMarker独家使用)
    void
    unregister_camera (
        SceneObject & camera_object);

    /// 注册几何数据(由GeometryData Marker独家使用)
    void
    register_geometry_data (
        SceneObject & geometry_object);

    /// 注销几何数据(由GeometryData Marker独家使用)
    void
    unregister_geometry_data (
        SceneObject & geometry_object);

    /// 注册光源(由LightMarker独家使用)
    void
    register_light (
        SceneObject & light_object);

    /// 注销光源(由LightMarker独家使用)
    void
    unregister_light (
        SceneObject & light_object);

    /// 注册TOPLEVEL物体SceneObject(由TransformMarker独家使用)
    void
    register_toplevel_object (
        SceneObject & scene_object);

    /// 注销TOPLEVEL物体SceneObject(由TransformMarker独家使用)
    void
    unregister_toplevel_object (
        SceneObject & scene_object);

    /// 销毁所有SceneObject
    void
    destroy_all_objects ();

private:
    /// 起始的SceneObject个数
    static constexpr uint16_t INIT_SCENEOBJECT_COUNT = 100;

    // === SCENE GRAPH === //
    /// 所有SceneObject的列表
    SceneObjectListT m_object_list;

    /// 照相机SceneObject列表
    SceneObjectListT m_camera_list;
    /// 几何体SceneObject列表
    SceneObjectListT m_geometry_list;
    /// 光源SceneObject列表
    SceneObjectListT m_light_list;
    /// TOPELEVEL(所有场景ROOT根节点的子节点列表)SceneObject列表
    SceneObjectListT m_toplevel_object_list;
    /// 主照相机(用来在窗口中渲染的照相机)
    SceneObject *    m_main_camera;
};
