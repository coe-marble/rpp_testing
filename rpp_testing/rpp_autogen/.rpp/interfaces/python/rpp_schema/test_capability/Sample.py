
from typing import List, Dict, Any, Tuple
from pydantic import (
    BaseModel, ConfigDict, RootModel,
    ValidationError, Field
)
from pydantic.dataclasses import dataclass
from typing import List, Dict, Any, Tuple

@dataclass(config=ConfigDict(extra="forbid", validate_assignment=True))
class Sample:

    def as_dict(self) -> Dict[str, Any]:

        return RootModel(self).model_dump()

    label: str = ""
    values: List[int] = Field(default_factory=list)
    cells: bytes = b''
    