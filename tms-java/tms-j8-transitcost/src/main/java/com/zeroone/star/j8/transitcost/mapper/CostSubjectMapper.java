package com.zeroone.star.j8.transitcost.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j8.transitcost.entity.CostSubjectDO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectNameVO;
import org.apache.ibatis.annotations.*;

import java.util.List;

/**
 * <p>
 * 费用科目 Mapper 接口
 * </p>
 *
 * @author smartass
 * @since 2026-11-23
 */
@Mapper
public interface CostSubjectMapper extends BaseMapper<CostSubjectDO> {

    @Select("SELECT category_id, category_name FROM t_car_cost_category WHERE deleted_flag = 0")
    List<CostSubjectNameVO> selectCategoryName();

}
