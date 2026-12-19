package com.zeroone.star.oilcard.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardAddDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardModifyDTO;
import com.zeroone.star.oilcard.entity.OilCard;
import com.zeroone.star.project.query.j7.oil.oilm.OilCardQuery;
import com.zeroone.star.project.vo.j7.oil.oilm.MasterCardNoVO;
import com.zeroone.star.project.vo.j7.oil.oilm.OilCardVO;

import java.util.List;

/**
 * <p>描述：油卡服务接口</p>
 * <p>版权：&copy;01星球</p>
 * @author jiuwei
 * @version 1.0.0
 */
public interface IOilCardService{

    /** 获取油卡列表（条件+分页） */
    PageDTO<OilCardVO> getOilCardList(OilCardQuery query);

    /** 获取主卡编号列表 */
    List<MasterCardNoVO> queryMasterCardNoList(Long enterpriseId);

    /** 新增油卡，返回新油卡的ID */
    Long addOilCard(OilCardAddDTO dto);

    /** 修改油卡 */
    void updateOilCard(OilCardModifyDTO dto);

    /** 删除油卡（支持批量），返回删除的ID */
    List<Long> deleteOilCard(List<Long> ids);
}
