package com.zeroone.star.j1.role.convert;

import com.zeroone.star.j1.role.entity.RoleDataScope;
import com.zeroone.star.j1.role.enums.DataScopeTypeEnum;
import com.zeroone.star.j1.role.enums.DataScopeViewTypeEnum;
import com.zeroone.star.project.dto.j1.role.SaveRoleDataScopeDTO;
import com.zeroone.star.project.vo.j1.role.DataScopeOptionVO;
import com.zeroone.star.project.vo.j1.role.DataScopeViewOptionVO;
import com.zeroone.star.project.vo.j1.role.RoleDataScopeVO;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;

import java.util.List;

@Mapper(componentModel = "spring")
public interface RoleDataScopeConvert {

    List<RoleDataScopeVO> roleDataScopeListToVOList(List<RoleDataScope> roleDataScopeList);

    @Mapping(target = "id", ignore = true)
    @Mapping(target = "roleId", ignore = true)
    @Mapping(target = "updateTime", ignore = true)
    @Mapping(target = "createTime", ignore = true)
    RoleDataScope scopeItemToEntity(SaveRoleDataScopeDTO.ScopeItem scopeItem);

    @Mapping(target = "dataScopeType", source = "value")
    @Mapping(target = "dataScopeTypeName", source = "name")
    @Mapping(target = "viewTypeList", ignore = true)
    DataScopeOptionVO dataScopeTypeEnumToVO(DataScopeTypeEnum dataScopeTypeEnum);

    @Mapping(target = "viewType", source = "value")
    @Mapping(target = "viewTypeName", source = "name")
    DataScopeViewOptionVO viewTypeEnumToVO(DataScopeViewTypeEnum viewTypeEnum);
}
