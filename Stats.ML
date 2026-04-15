(* OCaml Functional Statistics Calculator *)

(* Calculate mean using fold *)
let calculate_mean lst =
  let n = List.length lst in
  let sum = List.fold_left ( + ) 0 lst in
  float_of_int sum /. float_of_int n

(* Calculate median using sorted list *)
let calculate_median lst =
  let sorted = List.sort compare lst in
  let n = List.length sorted in
  let nth_elem i = List.nth sorted i in
  if n mod 2 = 1 then
    float_of_int (nth_elem (n / 2))
  else
    (float_of_int (nth_elem (n / 2 - 1)) +. float_of_int (nth_elem (n / 2))) /. 2.0

(* Build frequency map using fold *)
let build_freq_map lst =
  List.fold_left (fun map x ->
    let count = try List.assoc x map with Not_found -> 0 in
    (x, count + 1) :: (List.filter (fun (k, _) -> k <> x) map)
  ) [] lst

(* Calculate mode using frequency map *)
let calculate_mode lst =
  let freq_map = build_freq_map lst in
  let max_count = List.fold_left (fun acc (_, v) -> max acc v) 0 freq_map in
  List.filter_map (fun (k, v) ->
    if v = max_count then Some (k, v) else None
  ) freq_map
  |> List.sort (fun (a, _) (b, _) -> compare a b)

(* Pretty-print a list of ints *)
let print_int_list lst =
  let strs = List.map string_of_int lst in
  "[" ^ String.concat ", " strs ^ "]"

let () =
  let data = [4; 1; 2; 2; 3; 5; 2; 4; 4; 1] in
  Printf.printf "=== OCaml Functional Statistics Calculator ===\n";
  Printf.printf "Data: %s\n\n" (print_int_list data);

  Printf.printf "Mean:   %.2f\n" (calculate_mean data);
  Printf.printf "Median: %.2f\n" (calculate_median data);

  let modes = calculate_mode data in
  let mode_strs = List.map (fun (v, c) ->
    Printf.sprintf "%d (count: %d)" v c
  ) modes in
  Printf.printf "Mode(s): %s\n" (String.concat ", " mode_strs)