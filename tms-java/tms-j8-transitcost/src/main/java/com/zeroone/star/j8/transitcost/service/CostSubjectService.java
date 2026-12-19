package com.zeroone.star.j8.transitcost.service;

import com.zeroone.star.j8.transitcost.entity.CostSubjectDO;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectAddDTO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectDTO;
import com.zeroone.star.project.query.j8.transitcost.CostSubjectQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectNameVO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectVO;

import java.util.List;

/**
 * <p>
 * 费用科目 服务类
 * </p>
 *
 * @author smartass
 * @since 2026-11-23
 */
public interface CostSubjectService extends IService<CostSubjectDO> {

    /**
     * 获取费用科目名称列表
     * @return 费用科目名称列表
     */
    List<CostSubjectNameVO> listCostSubjectName();

    /**
     * 获取费用科目列表
     * @param costSubjectQuery 费用科目查询参数
     * @return 费用科目分页查询结果
     */
    PageDTO<CostSubjectVO> listCostSubject(CostSubjectQuery costSubjectQuery);

    /**
     * 新增费用科目
     * @param costSubjectAddDTO 费用科目新增参数
     * @return 新增记录的主键 ID；保存失败返回 null
     */
    Long saveCostSubject(CostSubjectAddDTO costSubjectAddDTO);

    /**
     * 修改费用科目
     * @param costSubjectDTO 费用科目修改参数
      * @return 修改结果
     */
    Boolean updateCostSubject(CostSubjectDTO costSubjectDTO);

    /**
     * 删除费用科目
     * @param costSubjectId 删除费用科目的id
     * @return 删除结果
     */
    Boolean removeCostSubject(Long costSubjectId);
}
