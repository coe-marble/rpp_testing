from rpp_common.parameter_helpers import append_namespace


class ComponentParameters:
    world_frame = append_namespace("map")
    body_frame = append_namespace("base_link")
