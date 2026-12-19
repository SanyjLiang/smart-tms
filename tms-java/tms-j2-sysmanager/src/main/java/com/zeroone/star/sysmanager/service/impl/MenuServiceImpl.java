package com.zeroone.star.sysmanager.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.vo.j2.sm.mm.MenuDetailVO;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j2.sm.mm.MenuAddDTO;
import com.zeroone.star.project.dto.j2.sm.mm.MenuModifyDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.sysmanager.entity.Menu;
import com.zeroone.star.sysmanager.exception.MenuBusinessException;
import com.zeroone.star.sysmanager.mapper.MenuMapper;
import com.zeroone.star.sysmanager.service.IMenuService;
import jakarta.validation.Validator;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.BeanUtils;
import org.springframework.beans.BeanWrapper;
import org.springframework.beans.BeanWrapperImpl;
import org.springframework.stereotype.Service;
import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j2.sm.mm.MenuQuery;
import com.zeroone.star.project.vo.j2.sm.mm.MenuVO;
import org.springframework.util.StringUtils;
import com.zeroone.star.project.vo.j2.sm.mm.MenuNameTreeVO;
import java.util.ArrayList;
import java.util.LinkedHashMap;
import java.util.List;
import org.springframework.transaction.annotation.Transactional;

import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Objects;
import java.util.Set;

/** 菜单新增、局部修改和删除。所有校验和写入在同一事务内完成。 */
/**
 * <p>
 * 菜单表 服务实现类
 * </p>
 *
 * @author 回到那时候
 * @since 2026-11-24
 */
@Service
@RequiredArgsConstructor
public class MenuServiceImpl extends ServiceImpl<MenuMapper, Menu> implements IMenuService {
    private static final Map<String, String> EDITABLE_COLUMNS = Map.ofEntries(
            Map.entry("menuName", "menu_name"), Map.entry("menuType", "menu_type"),
            Map.entry("platformFlag", "platform_flag"), Map.entry("parentId", "parent_id"),
            Map.entry("sort", "sort"), Map.entry("path", "path"), Map.entry("component", "component"),
            Map.entry("perms", "perms"), Map.entry("permsIdentifier", "perms_identifier"),
            Map.entry("icon", "icon"), Map.entry("contextMenuId", "context_menu_id"),
            Map.entry("frameFlag", "frame_flag"), Map.entry("cacheFlag", "cache_flag"),
            Map.entry("visibleFlag", "visible_flag"), Map.entry("disabledFlag", "disabled_flag"));

    private final UserHolder userHolder;
    private final Validator validator;

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addMenu(MenuAddDTO dto) {
        validate(dto);
        Long userId = currentUserId();
        Map<Long, Menu> structure = lockStructure();
        Menu menu = new Menu();
        BeanUtils.copyProperties(dto, menu);
        normalizeOptionalText(menu);
        validateStructure(menu, structure);
        LocalDateTime now = LocalDateTime.now();
        menu.setDeletedFlag(0);
        menu.setCreateUserId(userId);
        menu.setCreateTime(now);
        menu.setUpdateTime(now);
        if (baseMapper.insert(menu) != 1) {
            throw new MenuBusinessException("新增菜单失败");
        }
        return menu.getMenuId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyMenu(MenuModifyDTO dto) {
        if (dto == null) {
            throw invalid("修改参数不能为空");
        }
        var violations = validator.validate(dto);
        if (!violations.isEmpty()) {
            var violation = violations.iterator().next();
            throw invalid("[" + violation.getPropertyPath() + "]" + violation.getMessage());
        }
        if (dto.suppliedFields().isEmpty()) {
            throw invalid("至少提供一个待修改字段");
        }
        Long userId = currentUserId();
        Map<Long, Menu> structure = lockStructure();
        requireExisting(dto.getMenuId(), structure);
        Menu menu = baseMapper.selectById(dto.getMenuId());
        if (menu == null) {
            throw new MenuBusinessException("菜单不存在或已删除");
        }
        BeanWrapper target = new BeanWrapperImpl(menu);
        BeanWrapper patch = new BeanWrapperImpl(dto);
        for (String field : dto.suppliedFields()) {
            if (!EDITABLE_COLUMNS.containsKey(field)) {
                throw invalid("不支持的修改字段：" + field);
            }
            target.setPropertyValue(field, patch.getPropertyValue(field));
        }
        // 用新增模型校验合并后的完整业务状态，但不要求 PATCH 请求提供未修改字段。
        MenuAddDTO merged = new MenuAddDTO();
        BeanUtils.copyProperties(menu, merged);
        validate(merged);
        BeanUtils.copyProperties(merged, menu);
        normalizeOptionalText(menu);
        validateStructure(menu, structure);

        UpdateWrapper<Menu> update = new UpdateWrapper<Menu>().eq("menu_id", dto.getMenuId());
        for (String field : dto.suppliedFields()) {
            // 显式 set(null) 才能清空数据库列，不能依赖忽略 null 的 updateById。
            update.set(EDITABLE_COLUMNS.get(field), target.getPropertyValue(field));
        }
        update.set("update_user_id", userId).set("update_time", LocalDateTime.now());
        if (baseMapper.update(null, update) != 1) {
            throw new MenuBusinessException("修改菜单失败");
        }
        return menu.getMenuId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long removeMenu(Long menuId) {
        if (menuId == null || menuId <= 0) {
            throw invalid("待删除的菜单ID必须大于0");
        }
        Long userId = currentUserId();
        Map<Long, Menu> structure = lockStructure();
        requireExisting(menuId, structure);
        if (structure.values().stream().anyMatch(child -> Objects.equals(child.getParentId(), menuId))) {
            throw new MenuBusinessException("存在子菜单，请先删除子菜单");
        }
        baseMapper.deleteRoleLinks(menuId);
        baseMapper.deleteEmployeeLinks(menuId);
        UpdateWrapper<Menu> update = new UpdateWrapper<Menu>().eq("menu_id", menuId)
                .set("deleted_flag", 1).set("update_user_id", userId)
                .set("update_time", LocalDateTime.now());
        if (baseMapper.update(null, update) != 1) {
            throw new MenuBusinessException("删除菜单失败");
        }
        return menuId;
    }

    private Map<Long, Menu> lockStructure() {
        Map<Long, Menu> result = new HashMap<>();
        for (Menu node : baseMapper.selectStructureForUpdate()) {
            result.put(node.getMenuId(), node);
        }
        return result;
    }

    private void requireExisting(Long menuId, Map<Long, Menu> structure) {
        if (!structure.containsKey(menuId)) {
            throw new MenuBusinessException("菜单不存在或已删除");
        }
    }

    private void validateStructure(Menu menu, Map<Long, Menu> structure) {
        Long parentId = menu.getParentId();
        Set<Long> visited = new HashSet<>();
        boolean directParent = true;
        while (parentId != 0L) {
            if (Objects.equals(parentId, menu.getMenuId()) || !visited.add(parentId)) {
                throw new MenuBusinessException("父菜单不能是自身或后代，菜单关系不能成环");
            }
            Menu parent = structure.get(parentId);
            if (parent == null) {
                throw new MenuBusinessException("父菜单不存在或已删除");
            }
            if (directParent) {
                if (parent.getMenuType() != 1 && parent.getMenuType() != 2) {
                    throw new MenuBusinessException("只有目录或菜单能作为父菜单");
                }
                if (!Objects.equals(parent.getPlatformFlag(), menu.getPlatformFlag())) {
                    throw new MenuBusinessException("父子菜单必须属于同一平台");
                }
            }
            directParent = false;
            parentId = parent.getParentId();
            if (parentId == null) {
                throw new MenuBusinessException("父菜单层级数据不合法");
            }
        }
        if (menu.getMenuId() != null) {
            for (Menu child : structure.values()) {
                if (!Objects.equals(child.getParentId(), menu.getMenuId())) {
                    continue;
                }
                if (menu.getMenuType() == 3 || menu.getMenuType() == 4) {
                    throw new MenuBusinessException("存在子菜单，不能改为按钮或外链");
                }
                if (!Objects.equals(child.getPlatformFlag(), menu.getPlatformFlag())) {
                    throw new MenuBusinessException("修改平台归属会导致父子菜单平台不一致");
                }
            }
        }
    }

    private void validate(MenuAddDTO dto) {
        if (dto == null) {
            throw invalid("菜单参数不能为空");
        }
        var violations = validator.validate(dto);
        if (!violations.isEmpty()) {
            var violation = violations.iterator().next();
            throw invalid("[" + violation.getPropertyPath() + "]" + violation.getMessage());
        }
        checkTextCapacity(dto.getPerms(), "权限字符串");
        checkTextCapacity(dto.getPermsIdentifier(), "权限标识");
    }

    private void checkTextCapacity(String text, String label) {
        if (text != null && text.getBytes(StandardCharsets.UTF_8).length > 65535) {
            throw invalid(label + "超过TEXT字段存储容量");
        }
    }

    private void normalizeOptionalText(Menu menu) {
        menu.setPath(trim(menu.getPath()));
        menu.setComponent(trim(menu.getComponent()));
        menu.setPerms(trim(menu.getPerms()));
        menu.setPermsIdentifier(trim(menu.getPermsIdentifier()));
        menu.setIcon(trim(menu.getIcon()));
    }

    private String trim(String value) {
        return value == null ? null : value.trim();
    }

    private Long currentUserId() {
        try {
            UserDTO user = userHolder.getCurrentUser();
            if (user != null && user.getId() != null) {
                long id = Long.parseLong(user.getId());
                if (id > 0) {
                    return id;
                }
            }
        } catch (RuntimeException e) {
            // 不使用虚构的默认用户ID，也不把认证解析细节回显给客户端。
        }
        throw new MenuBusinessException("未获取有效登录用户，请先登录", ResultStatus.UNAUTHORIZED);
    }

    private MenuBusinessException invalid(String message) {
        return new MenuBusinessException(message, ResultStatus.PARAMS_INVALID);
    }

    @Override
    public MenuDetailVO queryMenuDetail(Long menuId) {
        Menu menu = getById(menuId);
        if (menu == null) {
            return null;
        }
        MenuDetailVO vo = new MenuDetailVO();
        BeanUtil.copyProperties(menu, vo);
        return vo;
    }
    @Override
    public PageDTO<MenuVO> queryMenuList(MenuQuery query) {

        Page<Menu> page = new Page<>(query.getPageIndex(), query.getPageSize());

        LambdaQueryWrapper<Menu> wrapper = new LambdaQueryWrapper<>();

        String keyword = query.getKeyword();
        if (StringUtils.hasText(keyword)) {
            wrapper.and(w -> w.like(Menu::getMenuName, keyword)
                    .or().like(Menu::getPath, keyword)
                    .or().like(Menu::getComponent, keyword)
                    .or().like(Menu::getPermsIdentifier, keyword));
        }
        wrapper.eq(query.getMenuType() != null, Menu::getMenuType, query.getMenuType())
                .eq(query.getPlatformFlag() != null, Menu::getPlatformFlag, query.getPlatformFlag())
                .eq(query.getDisabledFlag() != null, Menu::getDisabledFlag, query.getDisabledFlag())
                .eq(query.getFrameFlag() != null, Menu::getFrameFlag, query.getFrameFlag())
                .eq(query.getCacheFlag() != null, Menu::getCacheFlag, query.getCacheFlag())
                .eq(query.getVisibleFlag() != null, Menu::getVisibleFlag, query.getVisibleFlag());

        wrapper.last("ORDER BY sort IS NULL, sort, menu_id");
        Page<Menu> result = baseMapper.selectPage(page, wrapper);
        return PageDTO.create(result, MenuVO::new);
    }

    @Override
    public List<MenuNameTreeVO> queryMenuNameTree() {
        LambdaQueryWrapper<Menu> wrapper = new LambdaQueryWrapper<>();
        wrapper.last("ORDER BY sort IS NULL, sort, menu_id");
        List<Menu> menus = list(wrapper);
        if (menus == null || menus.isEmpty()) {
            return new ArrayList<>();
        }
        Map<Long, MenuNameTreeVO> nodeMap = new LinkedHashMap<>();
        for (Menu menu : menus) {
            MenuNameTreeVO node = new MenuNameTreeVO();
            BeanUtil.copyProperties(menu, node);
            node.setChildren(new ArrayList<>());
            nodeMap.put(menu.getMenuId(), node);
        }
        List<MenuNameTreeVO> roots = new ArrayList<>();
        for (Menu menu : menus) {
            MenuNameTreeVO node = nodeMap.get(menu.getMenuId());
            Long parentId = menu.getParentId();
            if (parentId == null || parentId == 0L) {
                roots.add(node);
                continue;
            }
            MenuNameTreeVO parent = nodeMap.get(parentId);
            if (parent != null) {
                parent.getChildren().add(node);
            }
        }
        for (MenuNameTreeVO node : nodeMap.values()) {
            if (node.getChildren().isEmpty()) {
                node.setChildren(null);
            }
        }
        return roots;
    }
}
