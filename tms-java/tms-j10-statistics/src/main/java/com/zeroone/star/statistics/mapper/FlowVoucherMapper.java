package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.vo.j10.operation.FlowVoucherVO;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/** 批量查询资金流水的凭证文件信息。 */
public interface FlowVoucherMapper {

    List<FlowVoucherVO> selectVoucherFiles(@Param("fileKeys") List<String> fileKeys);
}
