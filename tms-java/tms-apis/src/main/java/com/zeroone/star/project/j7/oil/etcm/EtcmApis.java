package com.zeroone.star.project.j7.oil.etcm;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmAddDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmDTO;
import com.zeroone.star.project.query.j7.oil.etcm.EtcmQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmIdVO;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmVO;
import org.springframework.web.multipart.MultipartFile;

import java.util.List;

public interface EtcmApis {
    /**
     * 获取ETC列表（条件+分页）
     * @param query
     * @return
     */

    JsonVO<PageDTO<EtcmVO>> queryEtcmList(EtcmQuery query);

    /**
     * 获取ETC编号列表
     * @return
     */
    JsonVO<List<EtcmIdVO>> queryEtcmIdList();

    /**
     * 新增ETC
     * @param dto
     * @return
     */
    JsonVO<Long> addEtcm(EtcmAddDTO dto);

    /**
     * 修改ETC
     * @param dto
     * @return
     */
    JsonVO<Long> modifyEtcm(EtcmDTO dto);

    /**
     * 删除ETC（支持批量）
     * @param ids
     * @return
     */
    JsonVO<List<Long>> removeEtcm(List<Long> ids);

    /**
     * 导入ETC
     * @param file
     * @return
     */
    JsonVO<String> importExcel(MultipartFile file);
}
