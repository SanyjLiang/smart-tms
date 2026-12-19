package com.zeroone.star.j1.role.convert;

import com.zeroone.star.j1.role.entity.Role;
import com.zeroone.star.project.dto.j1.role.RoleAddDTO;
import com.zeroone.star.project.dto.j1.role.RoleUpdateDTO;
import com.zeroone.star.project.vo.j1.role.RoleNameVO;
import com.zeroone.star.project.vo.j1.role.RoleVO;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;

import java.util.List;

@Mapper(componentModel = "spring")
public interface RoleConvert {
    List<RoleNameVO> roleListToRoleNameVOList(List<Role> roleList);

    List<RoleVO> roleListToRoleVOList(List<Role> roleList);

    @Mapping(target = "roleId", ignore = true)
    @Mapping(target = "updateTime", ignore = true)
    @Mapping(target = "createTime", ignore = true)
    Role roleAddDTOTORole(RoleAddDTO roleAddDTO);

    @Mapping(target = "enterpriseId", ignore = true)
    @Mapping(target = "updateTime", ignore = true)
    @Mapping(target = "createTime", ignore = true)
    Role roleUpdateDTOTORole(RoleUpdateDTO roleUpdateDTO);
}
