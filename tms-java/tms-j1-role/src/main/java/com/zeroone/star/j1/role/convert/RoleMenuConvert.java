package com.zeroone.star.j1.role.convert;

import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;
import com.zeroone.star.project.vo.j1.role.RoleMenuTreeVO;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;

import java.util.List;

@Mapper(componentModel = "spring")
public interface RoleMenuConvert {
    List<RoleMenuTreeVO> menuDetailVOSTORoleMenuTreeVOS(List<MenuDetailVO> menuDetailVOList);
    @Mapping(target = "children", ignore = true)
    RoleMenuTreeVO menuDetailVOTORoleMenuTreeVO(MenuDetailVO menuDetailVO);
}
