#include "External/Catch/catch_v2.hpp"
#include "UT_Config.hpp"

#if (SCENE_OBJECT_CHECKING == 1)
/// System headers
#include <new> /// std::nothrow
/// Library headers
#include "SceneGraph/Camera/CameraMarker.hpp"
#include "SceneGraph/Camera/OrthogonalCamera.hpp"
#include "SceneGraph/Camera/PerspectiveCamera.hpp"
#include "SceneGraph/Geometry/GeometryData.hpp"
#include "SceneGraph/Light/LightMarker.hpp"
#include "SceneGraph/Light/PointLight.hpp"
#include "SceneGraph/Light/RangedLight.hpp"
#include "SceneGraph/Light/SpotLight.hpp"
#include "SceneGraph/Light/SunLight.hpp"
#include "SceneGraph/MarkerTypeDepot.hpp"
#include "SceneGraph/ObjectMarker.hpp"
#include "SceneGraph/RenderScene.hpp"
#include "SceneGraph/SceneObject.hpp"
#include "SceneGraph/TransformMarker.hpp"


namespace
{

/// 测试support_multiple为TRUE时，同一SceneObject可以添加多个相同类型的Marker。
class RepeatableTestMarker final : public ObjectMarker
{
private:
    friend class ::SceneObject;

    typedef ObjectMarker SuperT;

    static
    ObjectMarker *
    create (
        SceneObject & marker_owner)
    {
        return new(std::nothrow) RepeatableTestMarker(marker_owner);
    }

    static
    bool
    destroy (
        ObjectMarker * & marker_object)
    {
        if (marker_object)
        {
            delete static_cast<RepeatableTestMarker*>(marker_object);
            marker_object = nullptr;
            return true;
        }
        else
        {
            return false;
        }
    }

    RepeatableTestMarker (
        SceneObject & marker_owner)
    :
        SuperT(marker_owner, ms_type_info.marker_name_id())
    {

    }

    ~RepeatableTestMarker ()
    {

    }

    DECLARE_MARKER_TYPE_INFO();
};


DEFINE_MARKER_TYPE_INFO(RepeatableTestMarker, create, destroy, true);

} /// namespace


/// TEST_CASE( name [, tags ] )
TEST_CASE("Checking SceneObject Marker", "[SceneObject Marker]")
{

    RenderScene * const scene = RenderScene::create_empty_scene();
    REQUIRE((scene != nullptr));

    SceneObject * const scene_object = scene->create_object(nullptr);
    REQUIRE((scene_object != nullptr));


    SECTION("Checking default TransformMarker and missing Marker lookup")
    {
        std::printf(
            "--- Checking default TransformMarker and missing Marker lookup...\n");

        TransformMarker * const transform_marker =
            scene_object->find_marker<TransformMarker>();
        REQUIRE((transform_marker != nullptr));
        REQUIRE((transform_marker == &scene_object->transform()));
        REQUIRE((scene_object->find_marker<ObjectMarker>() == transform_marker));

        const SceneObject & const_scene_object = *scene_object;
        REQUIRE((const_scene_object.find_marker<TransformMarker>() == transform_marker));
        REQUIRE((const_scene_object.find_marker<CameraMarker>() == nullptr));
        REQUIRE((const_scene_object.find_marker<LightMarker>() == nullptr));
        REQUIRE((const_scene_object.find_marker<GeometryData>() == nullptr));

        std::printf(
            "--- Checking default TransformMarker and missing Marker lookup: OK!\n");
    }

    SECTION("Checking exact and base CameraMarker lookup")
    {
        std::printf("--- Checking exact and base CameraMarker lookup...\n");

        PerspectiveCamera * const perspective_camera =
            scene_object->add_marker<PerspectiveCamera>();
        REQUIRE((perspective_camera != nullptr));
        REQUIRE((scene_object->find_marker<PerspectiveCamera>() == perspective_camera));
        REQUIRE((scene_object->find_marker<CameraMarker>() == perspective_camera));

        const SceneObject & const_scene_object = *scene_object;
        REQUIRE((const_scene_object.find_marker<CameraMarker>() == perspective_camera));

        /// 同一具体相机不可重复，同一SceneObject也不可添加另一种相机。
        REQUIRE((scene_object->add_marker<PerspectiveCamera>() == nullptr));
        REQUIRE((scene_object->add_marker<OrthogonalCamera>() == nullptr));

        /// 其它SceneObject仍可使用不同的相机类型。
        SceneObject * const another_object = scene->create_object(nullptr);
        REQUIRE((another_object != nullptr));
        OrthogonalCamera * const orthogonal_camera =
            another_object->add_marker<OrthogonalCamera>();
        REQUIRE((orthogonal_camera != nullptr));
        REQUIRE((another_object->find_marker<CameraMarker>() == orthogonal_camera));

        std::printf("--- Checking exact and base CameraMarker lookup: OK!\n");
    }

    SECTION("Checking exact and base LightMarker lookup")
    {
        std::printf("--- Checking exact and base LightMarker lookup...\n");

        PointLight * const point_light = scene_object->add_marker<PointLight>();
        REQUIRE((point_light != nullptr));
        REQUIRE((scene_object->find_marker<PointLight>() == point_light));
        REQUIRE((scene_object->find_marker<RangedLight>() == point_light));
        REQUIRE((scene_object->find_marker<LightMarker>() == point_light));

        /// 同一具体灯光不可重复，同一SceneObject也不可添加另一种灯光。
        REQUIRE((scene_object->add_marker<PointLight>() == nullptr));
        REQUIRE((scene_object->add_marker<SpotLight>() == nullptr));
        REQUIRE((scene_object->add_marker<SunLight>() == nullptr));

        /// 其它SceneObject仍可使用不同的灯光类型。
        SceneObject * const another_object = scene->create_object(nullptr);
        REQUIRE((another_object != nullptr));
        SpotLight * const spot_light = another_object->add_marker<SpotLight>();
        REQUIRE((spot_light != nullptr));
        REQUIRE((another_object->find_marker<RangedLight>() == spot_light));
        REQUIRE((another_object->find_marker<LightMarker>() == spot_light));

        std::printf("--- Checking exact and base LightMarker lookup: OK!\n");
    }

    SECTION("Checking unrelated Marker types can coexist")
    {
        std::printf("--- Checking unrelated Marker types can coexist...\n");

        PerspectiveCamera * const camera =
            scene_object->add_marker<PerspectiveCamera>();
        PointLight * const light = scene_object->add_marker<PointLight>();
        GeometryData * const geometry = scene_object->add_marker<GeometryData>();

        REQUIRE((camera != nullptr));
        REQUIRE((light != nullptr));
        REQUIRE((geometry != nullptr));
        REQUIRE((scene_object->find_marker<CameraMarker>() == camera));
        REQUIRE((scene_object->find_marker<LightMarker>() == light));
        REQUIRE((scene_object->find_marker<GeometryData>() == geometry));
        REQUIRE((scene_object->add_marker<GeometryData>() == nullptr));

        std::printf("--- Checking unrelated Marker types can coexist: OK!\n");
    }

    SECTION("Checking Marker types that support multiple instances")
    {
        std::printf(
            "--- Checking Marker types that support multiple instances...\n");

        RepeatableTestMarker * const first_marker =
            scene_object->add_marker<RepeatableTestMarker>();
        RepeatableTestMarker * const second_marker =
            scene_object->add_marker<RepeatableTestMarker>();

        REQUIRE((first_marker != nullptr));
        REQUIRE((second_marker != nullptr));
        REQUIRE((second_marker != first_marker));
        /// find_marker返回m_marker_list中的第一个匹配实例。
        REQUIRE((scene_object->find_marker<RepeatableTestMarker>() == first_marker));

        const SceneObject & const_scene_object = *scene_object;
        REQUIRE((const_scene_object.find_marker<RepeatableTestMarker>() == first_marker));

        std::printf("--- Checking Marker types that support multiple instances: OK!\n");
    }

} /// TEST_CASE("Checking SceneObject Marker", "[SceneObject Marker]")

#endif /// (SCENE_OBJECT_CHECKING == 1)
