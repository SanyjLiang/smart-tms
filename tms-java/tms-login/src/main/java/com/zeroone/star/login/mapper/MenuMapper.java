package com.zeroone.star.login.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.login.entity.menu.Menu;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 菜单 Mapper 接口
 * </p>
 * @author 阿伟
 */
public interface MenuMapper extends BaseMapper<Menu> {
    /**
     * 通过角色编码列表获取这些角色菜单的并集
     * @param roleCodes 角色编码列表
     * @param enterpriseId 企业ID
     * @return 返回菜单列表
     */
    List<Menu> selectByRoleCodes(@Param("roleCodes") List<String> roleCodes,
                                 @Param("enterpriseId") Long enterpriseId);
}
