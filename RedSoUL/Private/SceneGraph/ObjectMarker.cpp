/// Library headers
#include "SceneGraph/MarkerTypeDepot.hpp"
/// Self header
#include "SceneGraph/ObjectMarker.hpp"


DEFINE_ROOT_MARKER_TYPE_INFO(ObjectMarker);


ObjectMarker::ObjectMarker (
    SceneObject &         marker_owner,
    const StaticStringIdT marker_name_id)
:
    m_marker_owner(marker_owner),
    m_marker_name_id(marker_name_id)
{

}


ObjectMarker::~ObjectMarker ()
{

}
