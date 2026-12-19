package com.zeroone.star.sysmanager.service.impl;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaAddDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaDTO;
import com.zeroone.star.project.query.j2.sm.ar.AreaQuery;
import com.zeroone.star.project.vo.j2.sm.ar.AreaNodeVO;
import com.zeroone.star.project.vo.j2.sm.ar.AreaVO;
import com.zeroone.star.sysmanager.entity.AreaDO;
import com.zeroone.star.sysmanager.mapper.AreaMapper;
import com.zeroone.star.sysmanager.service.IAreaService;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.Collections;
import java.util.List;

/**
 * 地区管理业务实现。
 *
 * @author aliaosha
 * @version 1.0.0
 */
@Service
public class AreaServiceImpl extends ServiceImpl<AreaMapper, AreaDO> implements IAreaService {

    private static final long ROOT_PARENT_CODE = 0L;
    private static final int MAX_DEPTH = 4;
    private static final long MAX_AREA_CODE = 4294967295L;

    @Override
    public List<AreaNodeVO> queryAreaNameList(Long parentCode, String keyword) {
        long actualParentCode = parentCode == null ? ROOT_PARENT_CODE : parentCode;
        validateAreaCode(actualParentCode, "父级地区编码");
        String actualKeyword = keyword == null ? null : keyword.trim();
        return baseMapper.selectNodeList(actualParentCode, actualKeyword);
    }

    @Override
    public PageDTO<AreaVO> queryAreaList(AreaQuery query) {
        if (query == null) {
            throw new IllegalArgumentException("地区查询条件不能为空");
        }
        if (query.getParentCode() == null) {
            throw new IllegalArgumentException("父级地区编码不能为空");
        }
        validateAreaCode(query.getParentCode(), "父级地区编码");

        long pageIndex = query.getPageIndex() > 0 ? query.getPageIndex() : 1L;
        long pageSize = query.getPageSize() > 0 ? query.getPageSize() : 10L;
        Page<AreaVO> page = new Page<>(pageIndex, pageSize);
        baseMapper.selectAreaPage(page, query);

        PageDTO<AreaVO> result = PageDTO.create(page);
        if (result.getRows() == null) {
            result.setRows(Collections.emptyList());
        }
        return result;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long addArea(AreaAddDTO dto) {
        if (dto == null) {
            throw new IllegalArgumentException("新增地区数据不能为空");
        }
        validatePositiveAreaCode(dto.getAreaCode(), "地区编码");
        validateAreaCode(dto.getParentCode(), "父级地区编码");

        if (baseMapper.selectById(dto.getAreaCode()) != null) {
            throw new IllegalArgumentException("地区编码已存在");
        }

        int depth = calculateDepth(dto.getParentCode());

        AreaDO area = new AreaDO();
        area.setAreaCode(dto.getAreaCode());
        area.setParentCode(dto.getParentCode());
        area.setAreaName(dto.getAreaName().trim());
        area.setFullName(dto.getFullName().trim());
        area.setDepth(depth);

        if (baseMapper.insert(area) != 1) {
            throw new IllegalStateException("新增地区失败");
        }
        return area.getAreaCode();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long modifyArea(AreaDTO dto) {
        if (dto == null) {
            throw new IllegalArgumentException("修改地区数据不能为空");
        }
        validatePositiveAreaCode(dto.getAreaCode(), "地区编码");

        AreaDO existing = baseMapper.selectById(dto.getAreaCode());
        if (existing == null) {
            throw new IllegalArgumentException("地区不存在");
        }

        AreaDO update = new AreaDO();
        update.setAreaCode(dto.getAreaCode());
        update.setAreaName(dto.getAreaName().trim());
        update.setFullName(dto.getFullName().trim());

        if (baseMapper.updateById(update) != 1) {
            throw new IllegalStateException("修改地区失败");
        }
        return dto.getAreaCode();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long deleteArea(Long areaCode) {
        validatePositiveAreaCode(areaCode, "地区编码");

        AreaDO existing = baseMapper.selectById(areaCode);
        if (existing == null) {
            throw new IllegalArgumentException("地区不存在");
        }

        Long childCount = baseMapper.countByParentCode(areaCode);
        if (childCount != null && childCount > 0) {
            throw new IllegalArgumentException("该地区存在下级地区，不能删除");
        }
        if (baseMapper.deleteById(areaCode) != 1) {
            throw new IllegalStateException("删除地区失败");
        }
        return areaCode;
    }

    /**
     * 根据父级地区计算新增地区的层级。
     */
    private int calculateDepth(Long parentCode) {
        if (parentCode == null || parentCode == ROOT_PARENT_CODE) {
            return 1;
        }

        AreaDO parent = baseMapper.selectById(parentCode);
        if (parent == null) {
            throw new IllegalArgumentException("父级地区不存在");
        }
        if (parent.getDepth() == null) {
            throw new IllegalArgumentException("父级地区层级异常");
        }
        int depth = parent.getDepth() + 1;
        if (depth > MAX_DEPTH) {
            throw new IllegalArgumentException("地区最多支持4级，不能继续新增下级");
        }
        return depth;
    }

    /**
     * 校验地区主键必须为正整数。
     */
    private void validatePositiveAreaCode(Long areaCode, String fieldName) {
        validateAreaCode(areaCode, fieldName);
        if (areaCode == 0) {
            throw new IllegalArgumentException(fieldName + "必须大于0");
        }
    }

    /**
     * 校验地区编码范围。t_area.area_code 是 int unsigned。
     */
    private void validateAreaCode(Long areaCode, String fieldName) {
        if (areaCode == null || areaCode < 0) {
            throw new IllegalArgumentException(fieldName + "不能为空且不能小于0");
        }
        if (areaCode > MAX_AREA_CODE) {
            throw new IllegalArgumentException(fieldName + "超出数据库范围");
        }
    }
}
